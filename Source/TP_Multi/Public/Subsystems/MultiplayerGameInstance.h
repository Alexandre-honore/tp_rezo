// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Interfaces/OnlineSessionInterface.h"
#include "OnlineSessionSettings.h"
#include "MultiplayerGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class TP_MULTI_API UMultiplayerGameInstance : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:

	UMultiplayerGameInstance();
	
	UFUNCTION(BlueprintCallable)
    void FindSteamLobbies();
	
	UFUNCTION(BlueprintCallable)
	void CreateSteamLobby(int32 MaxPlayers);
	
	void JoinSteamLobby(const FOnlineSessionSearchResult& SearchResult);
	
	IOnlineSessionPtr SessionInterface;
	TSharedPtr<FOnlineSessionSearch> SessionSearch;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Appearance")
	FLinearColor SkinColor = FLinearColor::White;
	
protected:
    // Initialisation du Subsystem
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
public:
	
	UFUNCTION(BlueprintCallable)
	void CreateLobby(TSoftObjectPtr<UWorld> LevelRef);
	
	UFUNCTION(BlueprintCallable)
	void JoinGame(const FString& Address);
	
	void OnFindSessionsComplete(bool bWasSuccessful);
	FOnFindSessionsCompleteDelegate FindSessionsCompleteDelegate;
	FDelegateHandle FindSessionsCompleteDelegateHandle;
	
	void OnCreateSessionComplete(FName SessionName, bool bWasSuccessful);
	FOnCreateSessionCompleteDelegate CreateSessionCompleteDelegate;
	FDelegateHandle CreateSessionCompleteDelegateHandle;	
	
	void OnJoinSessionComplete(FName SessionName, EOnJoinSessionCompleteResult::Type Result);
	FOnJoinSessionCompleteDelegate JoinSessionCompleteDelegate;
	FDelegateHandle JoinSessionCompleteDelegateHandle;
	
	
};
