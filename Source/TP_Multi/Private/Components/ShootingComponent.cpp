// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/ShootingComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "TP_MultiPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/DamageableComponent.h"
#include "Components/LagCompensationComponent.h"

// Sets default values for this component's properties
UShootingComponent::UShootingComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UShootingComponent::BeginPlay()
{
	Super::BeginPlay();

	SetupInput();
	
}


// Called every frame
void UShootingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UShootingComponent::Shoot(const FInputActionValue& Value)
{
	APawn* Owner = Cast<APawn>(GetOwner());
	if (!Owner) return;
	
	UCameraComponent* OwnerCamera = Owner->FindComponentByClass<UCameraComponent>();
	if (!OwnerCamera) return;
	
	FVector CameraLocation = OwnerCamera->GetComponentLocation();
	FVector CameraForward = OwnerCamera->GetForwardVector();
	
	FVector Start = CameraLocation;
	FVector End = Start + (CameraForward * 5000.f);
	FVector TargetPoint = End;

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);
	
	//DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 1.0f, 0, 1.0f);
	
	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, QueryParams))
	{
		TargetPoint = HitResult.ImpactPoint;
	}
	
	Start = GetComponentLocation();
	
	FVector Direction = (TargetPoint - Start).GetSafeNormal();
	End = Start + (Direction * 5000.f); 
	
	//DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 1.0f, 0, 2.0f);
	
	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, QueryParams)) 
	{
		UDamageableComponent* Damageable = HitResult.GetActor()->FindComponentByClass<UDamageableComponent>();
		APawn* HitPawn = Cast<APawn>(HitResult.GetActor());
		
		if (HitPawn && Damageable && Owner->IsLocallyControlled())
		{
			ATP_MultiPlayerController* PC = Cast<ATP_MultiPlayerController>(Owner->GetController());
			if (PC)
			{
				float HitTime = PC->GetSynchronizedServerTime() - PC->GetSingleTripTime();
				ServerScoreRequest(HitPawn, HitTime, Start, End);
			}
		}
	}
	ServerPlayShootEffects(Start, End);
	OnWeaponFired.Broadcast(Start, End);
}

void UShootingComponent::ServerScoreRequest_Implementation(APawn* HitPawn, float HitTime,
	FVector_NetQuantize TraceStart, FVector_NetQuantize TraceEnd)
{
	
	if (!GetOwner()->HasAuthority())
	{
		return;
	}
	
	ULagCompensationComponent* LagComp = GetOwner()->FindComponentByClass<ULagCompensationComponent>();
	
	if (LagComp && HitPawn)
	{
		bool bValidHit = LagComp->ServerSideRewind(HitPawn, HitTime, TraceStart, TraceEnd);

		if (bValidHit)
		{
			UDamageableComponent* Damageable = HitPawn->FindComponentByClass<UDamageableComponent>();
			if (Damageable)
			{
				Damageable->TakeDamage(20.f);
			}
		}
		else
		{
			//GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("Tir refusé (Hit Rejected)"));
		}
	}
}


void UShootingComponent::ServerPlayShootEffects_Implementation(FVector Start, FVector End)
{
	MulticastPlayShootEffects(Start, End);
}

void UShootingComponent::MulticastPlayShootEffects_Implementation(FVector Start, FVector End)
{
	if (GetNetMode() == NM_DedicatedServer)
	{
		return;
	}
	
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	
	if (OwnerPawn && !OwnerPawn->IsLocallyControlled())
	{
		OnWeaponFired.Broadcast(Start, End);
	}
}

void UShootingComponent::SetupInput()
{
	if (!GetOwner()) return;

	APlayerController* PC = Cast<APlayerController>(GetOwner()->GetInstigatorController());
	
	if (!PC || !GetOwner()->InputComponent)
	{
		GetWorld()->GetTimerManager().SetTimer(TimerHandle_RetryInput, this, &UShootingComponent::SetupInput, 0.1f, false);
		return;
	}

	if (PC->IsLocalController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (ShootMappingContext)
			{
				Subsystem->AddMappingContext(ShootMappingContext, 0);
			}
		}
		
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(GetOwner()->InputComponent))
		{
			if (ShootAction)
			{
				EnhancedInputComponent->BindAction(ShootAction, ETriggerEvent::Started, this, &UShootingComponent::Shoot);
			}
		}
	}
}

