// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSCoopSystem.generated.h"

UENUM(BlueprintType)
enum class EGSCoopMode : uint8
{
	SinglePlayer	UMETA(DisplayName = "Single Player"),
	CoopHost		UMETA(DisplayName = "Co-op Host"),
	CoopClient		UMETA(DisplayName = "Co-op Client")
};

UENUM(BlueprintType)
enum class EGSCoopStatus : uint8
{
	Disconnected	UMETA(DisplayName = "Disconnected"),
	Connecting		UMETA(DisplayName = "Connecting"),
	Connected		UMETA(DisplayName = "Connected"),
	Disconnecting	UMETA(DisplayName = "Disconnecting")
};

UENUM(BlueprintType)
enum class EGSCoopPermission : uint8
{
	None			UMETA(DisplayName = "None"),
	JoinWorld		UMETA(DisplayName = "Join World"),
	JoinDomains		UMETA(DisplayName = "Join Domains"),
	JoinBosses		UMETA(DisplayName = "Join Bosses"),
	FullAccess		UMETA(DisplayName = "Full Access")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCoopPlayer
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PlayerName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 AdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString CurrentCharacter;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector Position = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FRotator Rotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSCoopPermission Permission = EGSCoopPermission::JoinWorld;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsOnline = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime JoinTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime LastSeen;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCoopSession
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SessionID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString HostName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString WorldName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxPlayers = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentPlayers = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSCoopPermission DefaultPermission = EGSCoopPermission::JoinWorld;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPasswordProtected = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Password;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime CreatedTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime LastActivity;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCoopInvite
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString InviteID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FromPlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ToPlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SessionID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Message;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSCoopPermission Permission = EGSCoopPermission::JoinWorld;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime SentTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime ExpireTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsAccepted = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsDeclined = false;
};

UCLASS()
class GENSHIN_API AGSCoopSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSCoopSystem();

protected:
	virtual void BeginPlay() override;

	// Co-op mode
	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	EGSCoopMode CoopMode = EGSCoopMode::SinglePlayer;

	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	EGSCoopStatus CoopStatus = EGSCoopStatus::Disconnected;

	// Current session
	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	FGSCoopSession CurrentSession;

	// Connected players
	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	TArray<FGSCoopPlayer> ConnectedPlayers;

	// Pending invites
	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	TArray<FGSCoopInvite> PendingInvites;

	// Available sessions
	UPROPERTY(BlueprintReadOnly, Category = "Co-op System")
	TArray<FGSCoopSession> AvailableSessions;

	// Co-op settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	int32 MaxPlayers = 4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	bool bAllowJoinDuringCombat = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	bool bAllowJoinDuringDomains = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	bool bAllowJoinDuringBosses = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	bool bAllowJoinDuringQuests = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	float InviteExpireTime = 300.0f; // 5 minutes

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Co-op System")
	float SessionTimeout = 1800.0f; // 30 minutes

public:	
	virtual void Tick(float DeltaTime) override;

	// Host session
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool HostSession(const FString& SessionName, const FString& WorldName, int32 PlayerLimit = 4, const FString& Password = TEXT(""));

	// Join session
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool JoinSession(const FString& SessionID, const FString& Password = TEXT(""));

	// Leave session
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool LeaveSession();

	// Disconnect from co-op
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool DisconnectFromCoop();

	// Send invite
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool SendInvite(const FString& PlayerID, const FString& Message = TEXT(""), EGSCoopPermission Permission = EGSCoopPermission::JoinWorld);

	// Accept invite
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool AcceptInvite(const FString& InviteID);

	// Decline invite
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool DeclineInvite(const FString& InviteID);

	// Kick player
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool KickPlayer(const FString& PlayerID);

	// Set player permission
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool SetPlayerPermission(const FString& PlayerID, EGSCoopPermission Permission);

	// Get connected players
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	TArray<FGSCoopPlayer> GetConnectedPlayers() const { return ConnectedPlayers; }

	// Get player by ID
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	FGSCoopPlayer GetPlayer(const FString& PlayerID) const;

	// Check if player is connected
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool IsPlayerConnected(const FString& PlayerID) const;

	// Get current session
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	FGSCoopSession GetCurrentSession() const { return CurrentSession; }

	// Get available sessions
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	TArray<FGSCoopSession> GetAvailableSessions() const { return AvailableSessions; }

	// Get pending invites
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	TArray<FGSCoopInvite> GetPendingInvites() const { return PendingInvites; }

	// Get co-op mode
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	EGSCoopMode GetCoopMode() const { return CoopMode; }

	// Get co-op status
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	EGSCoopStatus GetCoopStatus() const { return CoopStatus; }

	// Check if can join session
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool CanJoinSession(const FString& SessionID) const;

	// Check if can invite player
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool CanInvitePlayer(const FString& PlayerID) const;

	// Check if can kick player
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool CanKickPlayer(const FString& PlayerID) const;

	// Update player position
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void UpdatePlayerPosition(const FString& PlayerID, const FVector& Position, const FRotator& Rotation);

	// Update player character
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void UpdatePlayerCharacter(const FString& PlayerID, const FString& CharacterID);

	// Broadcast message to all players
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void BroadcastMessage(const FString& Message);

	// Send message to specific player
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void SendMessageToPlayer(const FString& PlayerID, const FString& Message);

	// Get player count
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	int32 GetPlayerCount() const { return ConnectedPlayers.Num(); }

	// Get max players
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	int32 GetMaxPlayers() const { return MaxPlayers; }

	// Check if session is full
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool IsSessionFull() const;

	// Check if is host
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool IsHost() const;

	// Check if is client
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool IsClient() const;

	// Check if is single player
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	bool IsSinglePlayer() const;

	// Refresh available sessions
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void RefreshAvailableSessions();

	// Clean up expired invites
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void CleanupExpiredInvites();

	// Clean up inactive sessions
	UFUNCTION(BlueprintCallable, Category = "Co-op System")
	void CleanupInactiveSessions();

	// Co-op events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerJoined, const FString&, PlayerID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLeft, const FString&, PlayerID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerKicked, const FString&, PlayerID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInviteReceived, const FString&, InviteID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInviteAccepted, const FString&, InviteID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInviteDeclined, const FString&, InviteID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionCreated, const FString&, SessionID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionJoined, const FString&, SessionID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionLeft, const FString&, SessionID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMessageReceived, const FString&, FromPlayerID, const FString&, Message);

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnPlayerJoined OnPlayerJoined;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnPlayerLeft OnPlayerLeft;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnPlayerKicked OnPlayerKicked;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnInviteReceived OnInviteReceived;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnInviteAccepted OnInviteAccepted;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnInviteDeclined OnInviteDeclined;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnSessionCreated OnSessionCreated;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnSessionJoined OnSessionJoined;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnSessionLeft OnSessionLeft;

	UPROPERTY(BlueprintAssignable, Category = "Co-op System")
	FOnMessageReceived OnMessageReceived;
};
