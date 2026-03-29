// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "ShootingComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponFiredDelegate, FVector, StartLocation, FVector, EndLocation);

class ATP_MultiCharacter;
struct FInputActionValue;
class UInputAction;
class UInputMappingContext;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TP_MULTI_API UShootingComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UShootingComponent();
	
	UPROPERTY(BlueprintAssignable, Category = "Shooting|Events")
	FOnWeaponFiredDelegate OnWeaponFired;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputMappingContext* ShootMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	UInputAction* ShootAction;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void Shoot(const FInputActionValue& Value);
	
	UFUNCTION(Server, Reliable)
	void ServerScoreRequest(APawn* HitPawn, float HitTime, FVector_NetQuantize TraceStart, FVector_NetQuantize TraceEnd);

	UFUNCTION(Server, Unreliable)
	void ServerPlayShootEffects(FVector Start, FVector End);
	
	UFUNCTION(NetMulticast, Unreliable)
	void MulticastPlayShootEffects(FVector Start, FVector End);
	
	UFUNCTION(BlueprintCallable)
	void SetupInput();
	
	FTimerHandle TimerHandle_RetryInput;
	

};
