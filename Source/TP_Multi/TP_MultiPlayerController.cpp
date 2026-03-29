// Copyright Epic Games, Inc. All Rights Reserved.


#include "TP_MultiPlayerController.h"

#include "EngineUtils.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "TP_Multi.h"
#include "Components/LagCompensationComponent.h"
#include "Widgets/Input/SVirtualJoystick.h"

void ATP_MultiPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogTP_Multi, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
	
	if (IsLocalController())
	{
		MaxBufferSamples = 10;
		BufferIndex = 0;
		SmoothedClientServerDelta = 0.0f;
		DeltaBuffer.Empty();
		
		GetWorldTimerManager().SetTimer(TimerHandle_Sync, this, &ATP_MultiPlayerController::RequestServerTime, 0.2f, true);
	}
}

void ATP_MultiPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
			
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

void ATP_MultiPlayerController::RequestServerTime()
{
	float MyLocalTime = GetWorld()->GetTimeSeconds();
	Server_RequestServerTime(MyLocalTime);
}

void ATP_MultiPlayerController::Server_RequestServerTime_Implementation(float ClientRequestTime)
{
	float ServerCurrentTime = GetWorld()->GetTimeSeconds();
	Client_ReportServerTime(ClientRequestTime, ServerCurrentTime);
}

void ATP_MultiPlayerController::Client_ReportServerTime_Implementation(float ClientRequestTime, float ServerTime)
{
	float Now = GetWorld()->GetTimeSeconds();
	
	float RTT = Now - ClientRequestTime;
	
	SingleTripTime = RTT * 0.5f;
	
	float EstimatedServerTime = ServerTime + SingleTripTime;
	
	float InstantDelta = EstimatedServerTime - Now;
	
	if (DeltaBuffer.Num() < MaxBufferSamples)
	{
		DeltaBuffer.Add(InstantDelta);
	}
	else
	{
		DeltaBuffer[BufferIndex] = InstantDelta;
		
		BufferIndex = (BufferIndex + 1) % MaxBufferSamples;
	}
	
	TArray<float> OrderedDeltaBuffer = DeltaBuffer;
	OrderedDeltaBuffer.Sort();
	
	if (OrderedDeltaBuffer.Num() >= 3)
	{
		float Sum = 0.0f;

		for (int32 i = 1; i < OrderedDeltaBuffer.Num() - 1; i++)
		{
			Sum += OrderedDeltaBuffer[i];
		}
		SmoothedClientServerDelta = Sum / (OrderedDeltaBuffer.Num() - 2);
	}
	else
	{
		SmoothedClientServerDelta = OrderedDeltaBuffer[OrderedDeltaBuffer.Num() / 2];
	}
	
	if (!bIsSync)
	{
		bIsSync = true;
	}
}

float ATP_MultiPlayerController::GetSynchronizedServerTime()
{
	return GetWorld()->GetTimeSeconds() + SmoothedClientServerDelta;
}

void ATP_MultiPlayerController::Server_SetMaxLagHistory_Implementation(float NewMaxLagHistory)
{
	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		APawn* CurrentPawn = *It;
		if (CurrentPawn)
		{
			ULagCompensationComponent* LagComp = CurrentPawn->FindComponentByClass<ULagCompensationComponent>();
			
			if (LagComp)
			{
				LagComp->MaxRecordTime = NewMaxLagHistory;
			}
		}
	}
}

void ATP_MultiPlayerController::Server_ToggleShowLagHistory_Implementation()
{
	for (TActorIterator<APawn> It(GetWorld()); It; ++It)
	{
		APawn* CurrentPawn = *It;
		if (CurrentPawn)
		{
			ULagCompensationComponent* LagComp = CurrentPawn->FindComponentByClass<ULagCompensationComponent>();
			
			if (LagComp)
			{
				LagComp->bShowHistory = !LagComp->bShowHistory;
			}
		}
	}
}
