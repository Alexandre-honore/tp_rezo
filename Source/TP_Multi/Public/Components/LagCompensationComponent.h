// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Containers/List.h"
#include "LagCompensationComponent.generated.h"


USTRUCT(BlueprintType)
struct FSavedMove
{
	GENERATED_BODY()

	UPROPERTY()
	FTransform CapsuleTransform;

	UPROPERTY()
	float Time;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TP_MULTI_API ULagCompensationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ULagCompensationComponent();
	
	TDoubleLinkedList<FSavedMove> SavedMoves;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lag Compensation")
	float MaxRecordTime = 2.0f;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Lag Compensation")
	bool bShowHistory = false;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	UFUNCTION(BlueprintCallable)
	void RecordMove();
	
	UFUNCTION(BlueprintCallable)
	void CleanUpHistory();
	
	UFUNCTION(BlueprintCallable)
	void ShowHistory();
	
	UFUNCTION(BlueprintCallable)
	bool ServerSideRewind(class APawn* HitPawn, float HitTime, const FVector& TraceStart, const FVector& TraceEnd);
		
};
