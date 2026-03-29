// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/DamageableComponent.h"

#include "Components/WidgetComponent.h"
#include "Net/UnrealNetwork.h"
#include "UI/LifeBar.h"

// Sets default values for this component's properties
UDamageableComponent::UDamageableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}


void UDamageableComponent::OnRep_CurrentHP()
{
	UpdateUI();
}

// Called when the game starts
void UDamageableComponent::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetOwner()->HasAuthority())
	{
		CurrentHP = MaxHP;
		SpawnPoint = GetOwner()->GetActorLocation();
	}
	
	if (WidgetClass && GetOwner())
	{
		HealthWidgetComp = NewObject<UWidgetComponent>(GetOwner());
		HealthWidgetComp->AttachToComponent(GetOwner()->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
		HealthWidgetComp->SetWidgetSpace(EWidgetSpace::Screen);
		HealthWidgetComp->SetRelativeLocation(FVector(0.f, 0.f, 50.f));
		HealthWidgetComp->SetDrawSize(FVector2D(200.f, 40.f));
		HealthWidgetComp->SetWidgetClass(WidgetClass);
		HealthWidgetComp->RegisterComponent();
		
		HealthWidgetComp->InitWidget();
       
		ULifeBar* UI = Cast<ULifeBar>(HealthWidgetComp->GetUserWidgetObject());
		if (UI)
		{
			UI->SetBarColor(LifeBarColor);
		}
       
		UpdateUI();
	}
}


// Called every frame
void UDamageableComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UDamageableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UDamageableComponent, CurrentHP);
}

void UDamageableComponent::TakeDamage(float DamageAmount)
{
	CurrentHP = FMath::Clamp(CurrentHP - DamageAmount, 0.f, MaxHP);
	UpdateUI();
	if (CurrentHP <= 0.f)
	{
		if (AActor* Owner = GetOwner())
		{
			Owner->SetActorHiddenInGame(true);
			Owner->SetActorEnableCollision(false);
			if (APawn* PawnOwner = Cast<APawn>(Owner))
			{
				if (APlayerController* PC = Cast<APlayerController>(PawnOwner->GetController()))
				{
					PC->SetIgnoreMoveInput(true);
					PC->SetIgnoreLookInput(true);
				}
			}
			FTimerHandle TimerHandle_Respawn;
			GetWorld()->GetTimerManager().SetTimer(TimerHandle_Respawn, this, &UDamageableComponent::Respawn, 3.f, false);
		}
	}
}

void UDamageableComponent::UpdateUI()
{
	if (HealthWidgetComp)
	{
		ULifeBar* UI = Cast<ULifeBar>(HealthWidgetComp->GetUserWidgetObject());
		if (UI)
		{
			UI->SetLifePercentage(CurrentHP / MaxHP);
		}
	}
}

void UDamageableComponent::Respawn()
{
	CurrentHP = MaxHP;
	UpdateUI();
	if (AActor* Owner = GetOwner())
	{
		Owner->SetActorHiddenInGame(false);
		Owner->SetActorEnableCollision(true);
		Owner->SetActorLocation(SpawnPoint);
		if (APawn* PawnOwner = Cast<APawn>(Owner))
		{
			if (APlayerController* PC = Cast<APlayerController>(PawnOwner->GetController()))
			{
				PC->SetIgnoreMoveInput(false);
				PC->SetIgnoreLookInput(false);
			}
		}
	}
}

