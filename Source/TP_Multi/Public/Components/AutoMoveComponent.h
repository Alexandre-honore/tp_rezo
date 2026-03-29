// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AutoMoveComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TP_MULTI_API UAutoMoveComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UAutoMoveComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	bool bIsAutoMoving = false;
	bool bAutoMovingForward = true;
	float AutoMoveAccumulatedDistance = 0.0f;
	FVector LastTickLocation;
	FVector AutoMoveDirection = FVector::ZeroVector;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "Test")
	void ToggleAutoMove();
	
};
