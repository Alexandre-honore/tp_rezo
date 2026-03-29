// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TP_MultiPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings
 */
UCLASS(abstract)
class ATP_MultiPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;
	
	TArray<float> DeltaBuffer;
	
	int32 BufferIndex;
	
	int32 MaxBufferSamples;
	
	float SmoothedClientServerDelta = 0.0f;
	
	FTimerHandle TimerHandle_Sync;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Network")
	bool bIsSync = false;
	
	void RequestServerTime();

	UFUNCTION(Server, Reliable)
	void Server_RequestServerTime(float ClientRequestTime);

	UFUNCTION(Client, Reliable)
	void Client_ReportServerTime(float ClientRequestTime, float ServerTime);
	
	float SingleTripTime = 0.0f;
	
public:
	UFUNCTION(BlueprintCallable, Category = "Network")
	float GetSynchronizedServerTime();
	
	UFUNCTION(BlueprintCallable, Category = "Network")
	float GetSingleTripTime() const { return SingleTripTime; }

    UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Lag Compensation")
    void Server_ToggleShowLagHistory();
	
	UFUNCTION(BlueprintCallable, Server, Reliable, Category = "Lag Compensation")
	void Server_SetMaxLagHistory(float NewMaxLagHistory);
};
