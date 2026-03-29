// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/MultiPlayerState.h"
#include "TP_MultiCharacter.h"
#include "Subsystems/MultiplayerGameInstance.h"

void AMultiPlayerState::OnRep_SkinColor() const
{
	if (ATP_MultiCharacter* MyChar = Cast<ATP_MultiCharacter>(GetPawn()))
	{
		MyChar->UpdateSkinColor(SkinColor);
	}
}

void AMultiPlayerState::ChangeSkinColor(FLinearColor NewColor)
{
	if (HasAuthority())
	{
		SkinColor = NewColor;
		OnRep_SkinColor();
	}
	else
	{
		Server_SetSkinColor(NewColor);
	}
}

void AMultiPlayerState::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* MyPC = GetPlayerController();
	
	if (MyPC && MyPC->IsLocalController())
	{
		UMultiplayerGameInstance* Subsystem = GetGameInstance()->GetSubsystem<UMultiplayerGameInstance>();
		
		if (Subsystem && SkinColor == FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f))
		{
			Server_SetSkinColor(Subsystem->SkinColor);
		}
	}
}

void AMultiPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AMultiPlayerState, SkinColor);
}

void AMultiPlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);
	
	if (AMultiPlayerState* MultiPlayerState = Cast<AMultiPlayerState>(PlayerState))
	{
		MultiPlayerState->SkinColor = SkinColor;
	}
}

void AMultiPlayerState::Server_SetSkinColor_Implementation(FLinearColor NewColor)
{
	SkinColor = NewColor;
	
	OnRep_SkinColor();
}
