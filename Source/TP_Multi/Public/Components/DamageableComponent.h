// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DamageableComponent.generated.h"


class ULifeBar;
class UWidgetComponent;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TP_MULTI_API UDamageableComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDamageableComponent();
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<ULifeBar> WidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	FLinearColor LifeBarColor = FLinearColor::Green;
	
	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MaxHP = 100.0f;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentHP)
	float CurrentHP = 100.0f;

	UFUNCTION()
	void OnRep_CurrentHP();
	
	UPROPERTY()
	UWidgetComponent* HealthWidgetComp;
	
	UPROPERTY()
	FVector SpawnPoint;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void TakeDamage(float DamageAmount);
	
	void UpdateUI();
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void Respawn();
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly)
	void SetSpawnPoint(FVector NewSpawnPoint) { SpawnPoint = NewSpawnPoint; }
};
