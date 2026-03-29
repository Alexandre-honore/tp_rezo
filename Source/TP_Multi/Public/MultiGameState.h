// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "MultiGameState.generated.h"

/**
 * 
 */
UCLASS()
class TP_MULTI_API AMultiGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GameMode")
	int CurrentPlayers = 0;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GameMode")
	int MaxPlayers = 4;
	
	UPROPERTY(Replicated, BlueprintReadOnly)
	float TargetEndTime;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GameMode")
	bool bGameStarted = false;
	
	void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
