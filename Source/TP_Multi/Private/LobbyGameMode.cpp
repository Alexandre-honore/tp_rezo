// Fill out your copyright notice in the Description page of Project Settings.


#include "LobbyGameMode.h"

#include "MultiGameState.h"
#include "Kismet/GameplayStatics.h"

class AMultiGameState;

void ALobbyGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	
	if (AMultiGameState* MyGameState = GetGameState<AMultiGameState>())
	{
		MyGameState->CurrentPlayers++;
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, FString::Printf(TEXT("Player Joined! Current Players: %d"), MyGameState->CurrentPlayers));
		if (MyGameState->CurrentPlayers >= 2 && !MyGameState->bGameStarted)
		{
			StartGame();
			MyGameState->bGameStarted = true;
		}
	}
}

void ALobbyGameMode::StartGame()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Starting Game!"));
	AMultiGameState* MyGameState = GetGameState<AMultiGameState>();
	if (MyGameState)
	{
		MyGameState->TargetEndTime = GetWorld()->GetTimeSeconds() + 5.0f;
		
		bUseSeamlessTravel = true;
		
		GetWorldTimerManager().SetTimer(TimerHandle_StartGame, this, &ALobbyGameMode::TravelToGameMap, 5, false);
	}
}

void ALobbyGameMode::TravelToGameMap()
{
	GetWorld()->ServerTravel("/Game/ThirdPerson/Lvl_ThirdPerson");
}
