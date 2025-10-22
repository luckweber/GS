// Fill out your copyright notice in the Description page of Project Settings.

#include "Coop/GSCoopSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

AGSCoopSystem::AGSCoopSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CoopMode = EGSCoopMode::SinglePlayer;
	CoopStatus = EGSCoopStatus::Disconnected;
	MaxPlayers = 4;
	bAllowJoinDuringCombat = false;
	bAllowJoinDuringDomains = false;
	bAllowJoinDuringBosses = false;
	bAllowJoinDuringQuests = false;
	InviteExpireTime = 300.0f;
	SessionTimeout = 1800.0f;
}

void AGSCoopSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSCoopSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Clean up expired invites
	CleanupExpiredInvites();

	// Clean up inactive sessions
	CleanupInactiveSessions();
}

bool AGSCoopSystem::HostSession(const FString& SessionName, const FString& WorldName, int32 PlayerLimit, const FString& Password)
{
	// Check if already in a session
	if (CoopStatus != EGSCoopStatus::Disconnected)
	{
		return false;
	}

	// Create new session
	CurrentSession.SessionID = FString::Printf(TEXT("Session_%d"), FDateTime::Now().ToUnixTimestamp());
	CurrentSession.HostName = SessionName;
	CurrentSession.WorldName = WorldName;
	CurrentSession.MaxPlayers = PlayerLimit;
	CurrentSession.CurrentPlayers = 1;
	CurrentSession.DefaultPermission = EGSCoopPermission::JoinWorld;
	CurrentSession.bIsPasswordProtected = !Password.IsEmpty();
	CurrentSession.Password = Password;
	CurrentSession.CreatedTime = FDateTime::Now();
	CurrentSession.LastActivity = FDateTime::Now();

	// Set co-op mode
	CoopMode = EGSCoopMode::CoopHost;
	CoopStatus = EGSCoopStatus::Connected;

	// Add host to connected players
	FGSCoopPlayer HostPlayer;
	HostPlayer.PlayerID = TEXT("Host");
	HostPlayer.PlayerName = SessionName;
	HostPlayer.AdventureRank = 1;
	HostPlayer.CurrentCharacter = TEXT("Traveler");
	HostPlayer.Position = FVector::ZeroVector;
	HostPlayer.Rotation = FRotator::ZeroRotator;
	HostPlayer.Permission = EGSCoopPermission::FullAccess;
	HostPlayer.bIsOnline = true;
	HostPlayer.JoinTime = FDateTime::Now();
	HostPlayer.LastSeen = FDateTime::Now();
	ConnectedPlayers.Add(HostPlayer);

	// Add to available sessions
	AvailableSessions.Add(CurrentSession);

	// Broadcast session created event
	OnSessionCreated.Broadcast(CurrentSession.SessionID);

	UE_LOG(LogTemp, Warning, TEXT("Co-op session created: %s"), *CurrentSession.SessionID);
	return true;
}

bool AGSCoopSystem::JoinSession(const FString& SessionID, const FString& Password)
{
	// Check if already in a session
	if (CoopStatus != EGSCoopStatus::Disconnected)
	{
		return false;
	}

	// Find session
	FGSCoopSession* Session = nullptr;
	for (FGSCoopSession& AvailableSession : AvailableSessions)
	{
		if (AvailableSession.SessionID == SessionID)
		{
			Session = &AvailableSession;
			break;
		}
	}

	if (!Session)
	{
		return false;
	}

	// Check if session is full
	if (Session->CurrentPlayers >= Session->MaxPlayers)
	{
		return false;
	}

	// Check password
	if (Session->bIsPasswordProtected && Session->Password != Password)
	{
		return false;
	}

	// Set current session
	CurrentSession = *Session;
	CurrentSession.CurrentPlayers++;

	// Set co-op mode
	CoopMode = EGSCoopMode::CoopClient;
	CoopStatus = EGSCoopStatus::Connected;

	// Add client to connected players
	FGSCoopPlayer ClientPlayer;
	ClientPlayer.PlayerID = FString::Printf(TEXT("Client_%d"), FDateTime::Now().ToUnixTimestamp());
	ClientPlayer.PlayerName = TEXT("Player");
	ClientPlayer.AdventureRank = 1;
	ClientPlayer.CurrentCharacter = TEXT("Traveler");
	ClientPlayer.Position = FVector::ZeroVector;
	ClientPlayer.Rotation = FRotator::ZeroRotator;
	ClientPlayer.Permission = Session->DefaultPermission;
	ClientPlayer.bIsOnline = true;
	ClientPlayer.JoinTime = FDateTime::Now();
	ClientPlayer.LastSeen = FDateTime::Now();
	ConnectedPlayers.Add(ClientPlayer);

	// Broadcast session joined event
	OnSessionJoined.Broadcast(SessionID);

	UE_LOG(LogTemp, Warning, TEXT("Joined co-op session: %s"), *SessionID);
	return true;
}

bool AGSCoopSystem::LeaveSession()
{
	if (CoopStatus == EGSCoopStatus::Disconnected)
	{
		return false;
	}

	// Remove from available sessions
	AvailableSessions.RemoveAll([this](const FGSCoopSession& Session) {
		return Session.SessionID == CurrentSession.SessionID;
	});

	// Clear connected players
	ConnectedPlayers.Empty();

	// Reset co-op mode
	CoopMode = EGSCoopMode::SinglePlayer;
	CoopStatus = EGSCoopStatus::Disconnected;

	// Clear current session
	CurrentSession = FGSCoopSession();

	// Broadcast session left event
	OnSessionLeft.Broadcast(CurrentSession.SessionID);

	UE_LOG(LogTemp, Warning, TEXT("Left co-op session"));
	return true;
}

bool AGSCoopSystem::DisconnectFromCoop()
{
	return LeaveSession();
}

bool AGSCoopSystem::SendInvite(const FString& PlayerID, const FString& Message, EGSCoopPermission Permission)
{
	// Check if can invite player
	if (!CanInvitePlayer(PlayerID))
	{
		return false;
	}

	// Create invite
	FGSCoopInvite Invite;
	Invite.InviteID = FString::Printf(TEXT("Invite_%d"), FDateTime::Now().ToUnixTimestamp());
	Invite.FromPlayerID = TEXT("Host"); // This would be the actual host player ID
	Invite.ToPlayerID = PlayerID;
	Invite.SessionID = CurrentSession.SessionID;
	Invite.Message = Message;
	Invite.Permission = Permission;
	Invite.SentTime = FDateTime::Now();
	Invite.ExpireTime = FDateTime::Now() + FTimespan::FromSeconds(InviteExpireTime);
	Invite.bIsAccepted = false;
	Invite.bIsDeclined = false;

	// Add to pending invites
	PendingInvites.Add(Invite);

	// Broadcast invite received event
	OnInviteReceived.Broadcast(Invite.InviteID);

	UE_LOG(LogTemp, Warning, TEXT("Invite sent to player: %s"), *PlayerID);
	return true;
}

bool AGSCoopSystem::AcceptInvite(const FString& InviteID)
{
	// Find invite
	for (FGSCoopInvite& Invite : PendingInvites)
	{
		if (Invite.InviteID == InviteID && !Invite.bIsAccepted && !Invite.bIsDeclined)
		{
			// Check if invite is expired
			if (FDateTime::Now() > Invite.ExpireTime)
			{
				return false;
			}

			// Accept invite
			Invite.bIsAccepted = true;

			// Join session
			bool bSuccess = JoinSession(Invite.SessionID);
			if (bSuccess)
			{
				// Broadcast invite accepted event
				OnInviteAccepted.Broadcast(InviteID);
				UE_LOG(LogTemp, Warning, TEXT("Invite accepted: %s"), *InviteID);
			}

			return bSuccess;
		}
	}

	return false;
}

bool AGSCoopSystem::DeclineInvite(const FString& InviteID)
{
	// Find invite
	for (FGSCoopInvite& Invite : PendingInvites)
	{
		if (Invite.InviteID == InviteID && !Invite.bIsAccepted && !Invite.bIsDeclined)
		{
			// Decline invite
			Invite.bIsDeclined = true;

			// Broadcast invite declined event
			OnInviteDeclined.Broadcast(InviteID);
			UE_LOG(LogTemp, Warning, TEXT("Invite declined: %s"), *InviteID);
			return true;
		}
	}

	return false;
}

bool AGSCoopSystem::KickPlayer(const FString& PlayerID)
{
	// Check if can kick player
	if (!CanKickPlayer(PlayerID))
	{
		return false;
	}

	// Find and remove player
	for (int32 i = 0; i < ConnectedPlayers.Num(); i++)
	{
		if (ConnectedPlayers[i].PlayerID == PlayerID)
		{
			ConnectedPlayers.RemoveAt(i);
			CurrentSession.CurrentPlayers--;

			// Broadcast player kicked event
			OnPlayerKicked.Broadcast(PlayerID);
			UE_LOG(LogTemp, Warning, TEXT("Player kicked: %s"), *PlayerID);
			return true;
		}
	}

	return false;
}

bool AGSCoopSystem::SetPlayerPermission(const FString& PlayerID, EGSCoopPermission Permission)
{
	// Find player
	for (FGSCoopPlayer& Player : ConnectedPlayers)
	{
		if (Player.PlayerID == PlayerID)
		{
			Player.Permission = Permission;
			UE_LOG(LogTemp, Warning, TEXT("Player permission updated: %s"), *PlayerID);
			return true;
		}
	}

	return false;
}

FGSCoopPlayer AGSCoopSystem::GetPlayer(const FString& PlayerID) const
{
	for (const FGSCoopPlayer& Player : ConnectedPlayers)
	{
		if (Player.PlayerID == PlayerID)
		{
			return Player;
		}
	}
	return FGSCoopPlayer();
}

bool AGSCoopSystem::IsPlayerConnected(const FString& PlayerID) const
{
	return ConnectedPlayers.ContainsByPredicate([PlayerID](const FGSCoopPlayer& Player) {
		return Player.PlayerID == PlayerID;
	});
}

bool AGSCoopSystem::CanJoinSession(const FString& SessionID) const
{
	// Check if already in a session
	if (CoopStatus != EGSCoopStatus::Disconnected)
	{
		return false;
	}

	// Find session
	for (const FGSCoopSession& Session : AvailableSessions)
	{
		if (Session.SessionID == SessionID)
		{
			// Check if session is full
			if (Session.CurrentPlayers >= Session.MaxPlayers)
			{
				return false;
			}

			// Check if can join during current activity
			// This would typically check current game state
			// For now, assume always true

			return true;
		}
	}

	return false;
}

bool AGSCoopSystem::CanInvitePlayer(const FString& PlayerID) const
{
	// Check if is host
	if (!IsHost())
	{
		return false;
	}

	// Check if session is full
	if (IsSessionFull())
	{
		return false;
	}

	// Check if player is already connected
	if (IsPlayerConnected(PlayerID))
	{
		return false;
	}

	// Check if already invited
	for (const FGSCoopInvite& Invite : PendingInvites)
	{
		if (Invite.ToPlayerID == PlayerID && !Invite.bIsAccepted && !Invite.bIsDeclined)
		{
			return false;
		}
	}

	return true;
}

bool AGSCoopSystem::CanKickPlayer(const FString& PlayerID) const
{
	// Check if is host
	if (!IsHost())
	{
		return false;
	}

	// Check if player is connected
	if (!IsPlayerConnected(PlayerID))
	{
		return false;
	}

	// Check if trying to kick self
	if (PlayerID == TEXT("Host"))
	{
		return false;
	}

	return true;
}

void AGSCoopSystem::UpdatePlayerPosition(const FString& PlayerID, const FVector& Position, const FRotator& Rotation)
{
	// Find player
	for (FGSCoopPlayer& Player : ConnectedPlayers)
	{
		if (Player.PlayerID == PlayerID)
		{
			Player.Position = Position;
			Player.Rotation = Rotation;
			Player.LastSeen = FDateTime::Now();
			break;
		}
	}
}

void AGSCoopSystem::UpdatePlayerCharacter(const FString& PlayerID, const FString& CharacterID)
{
	// Find player
	for (FGSCoopPlayer& Player : ConnectedPlayers)
	{
		if (Player.PlayerID == PlayerID)
		{
			Player.CurrentCharacter = CharacterID;
			Player.LastSeen = FDateTime::Now();
			break;
		}
	}
}

void AGSCoopSystem::BroadcastMessage(const FString& Message)
{
	// This would typically send message to all connected players
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Broadcast message: %s"), *Message);
}

void AGSCoopSystem::SendMessageToPlayer(const FString& PlayerID, const FString& Message)
{
	// This would typically send message to specific player
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Message to %s: %s"), *PlayerID, *Message);
}

bool AGSCoopSystem::IsSessionFull() const
{
	return CurrentSession.CurrentPlayers >= CurrentSession.MaxPlayers;
}

bool AGSCoopSystem::IsHost() const
{
	return CoopMode == EGSCoopMode::CoopHost;
}

bool AGSCoopSystem::IsClient() const
{
	return CoopMode == EGSCoopMode::CoopClient;
}

bool AGSCoopSystem::IsSinglePlayer() const
{
	return CoopMode == EGSCoopMode::SinglePlayer;
}

void AGSCoopSystem::RefreshAvailableSessions()
{
	// This would typically refresh available sessions from server
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Refreshing available sessions"));
}

void AGSCoopSystem::CleanupExpiredInvites()
{
	FDateTime CurrentTime = FDateTime::Now();
	
	// Remove expired invites
	PendingInvites.RemoveAll([CurrentTime](const FGSCoopInvite& Invite) {
		return CurrentTime > Invite.ExpireTime;
	});
}

void AGSCoopSystem::CleanupInactiveSessions()
{
	FDateTime CurrentTime = FDateTime::Now();
	
	// Remove inactive sessions
	AvailableSessions.RemoveAll([CurrentTime, this](const FGSCoopSession& Session) {
		return CurrentTime > Session.LastActivity + FTimespan::FromSeconds(SessionTimeout);
	});
}
