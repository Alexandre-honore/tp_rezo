// Fill out your copyright notice in the Description page of Project Settings.


#include "MultiGameState.h"

#include "Net/UnrealNetwork.h"


void AMultiGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AMultiGameState, TargetEndTime);
}
