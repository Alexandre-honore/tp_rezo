#include "Components/AutoMoveComponent.h"
#include "GameFramework/Character.h"

UAutoMoveComponent::UAutoMoveComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
}

void UAutoMoveComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UAutoMoveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    
	ACharacter* OwnerCharacter = Cast<ACharacter>(GetOwner());
	
	if (!OwnerCharacter || !OwnerCharacter->IsLocallyControlled()) return;

	if (bIsAutoMoving)
	{
		AutoMoveAccumulatedDistance += DeltaTime;
		
		if (AutoMoveAccumulatedDistance >= 2.0f)
		{
			bAutoMovingForward = !bAutoMovingForward;
			AutoMoveAccumulatedDistance = 0.0f;
		}
       
		float DirectionScale = bAutoMovingForward ? 1.0f : -1.0f;
		
		OwnerCharacter->AddMovementInput(AutoMoveDirection, DirectionScale, true);
	}
}

void UAutoMoveComponent::ToggleAutoMove()
{
	bIsAutoMoving = !bIsAutoMoving;

	if (bIsAutoMoving)
	{
		bAutoMovingForward = true;
		AutoMoveAccumulatedDistance = 0.0f;
		AutoMoveDirection = GetOwner()->GetActorForwardVector();
	}
}