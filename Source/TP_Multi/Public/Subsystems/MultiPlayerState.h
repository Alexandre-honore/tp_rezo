// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Net/UnrealNetwork.h"
#include "MultiPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class TP_MULTI_API AMultiPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(ReplicatedUsing=OnRep_SkinColor, BlueprintReadWrite, Category="Appearance")
	FLinearColor SkinColor = FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f);
	
	UFUNCTION(Server, Reliable, BlueprintCallable)
	void Server_SetSkinColor(FLinearColor NewColor);
	
	UFUNCTION()
	void OnRep_SkinColor() const;
	
	UFUNCTION(BlueprintCallable)
	void ChangeSkinColor(FLinearColor NewColor);
	
protected:
	
	virtual void BeginPlay() override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void CopyProperties(APlayerState* PlayerState) override;
	
};
