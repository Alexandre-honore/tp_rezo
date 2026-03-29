// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/LagCompensationComponent.h"

#include "TP_MultiCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"

// Sets default values for this component's properties
ULagCompensationComponent::ULagCompensationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
}


// Called when the game starts
void ULagCompensationComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void ULagCompensationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (GetOwner()->HasAuthority())
	{
		RecordMove();
		CleanUpHistory();
		if (bShowHistory) ShowHistory();
	}
}

void ULagCompensationComponent::RecordMove()
{
	if (ACharacter* character = Cast<ACharacter>(GetOwner()))
	{
		if (UCapsuleComponent* capsule = character->GetCapsuleComponent())
		{
			FSavedMove NewMove;
			NewMove.CapsuleTransform = capsule->GetComponentTransform();
			NewMove.Time = GetWorld()->GetTimeSeconds();
			SavedMoves.AddHead(NewMove);
		}
	}
}

void ULagCompensationComponent::CleanUpHistory()
{
	while (SavedMoves.Num() > 0 && SavedMoves.GetTail()->GetValue().Time < GetWorld()->GetTimeSeconds() - MaxRecordTime)
	{
		SavedMoves.RemoveNode(SavedMoves.GetTail());
	}
}

void ULagCompensationComponent::ShowHistory()
{
	for (TDoubleLinkedList<FSavedMove>::TDoubleLinkedListNode* Node = SavedMoves.GetHead(); Node != nullptr; Node = Node->GetNextNode())
	{
		DrawDebugCapsule(GetWorld(), Node->GetValue().CapsuleTransform.GetLocation(), 88.0f, 34.0f, Node->GetValue().CapsuleTransform.GetRotation(), FColor::Red, false, PrimaryComponentTick.TickInterval, 0, 1.0f);
	}
}

bool ULagCompensationComponent::ServerSideRewind(class APawn* HitPawn, float HitTime,
	const FVector& TraceStart, const FVector& TraceEnd)
{
	ULagCompensationComponent* TargetLagComp = HitPawn->FindComponentByClass<ULagCompensationComponent>();
	
	if (!TargetLagComp || TargetLagComp->SavedMoves.Num() == 0)
	{
		return false;
	}

	FSavedMove OlderFrame;
	FSavedMove NewerFrame;
	bool bFound = false;
	
	for (auto Node = TargetLagComp->SavedMoves.GetHead(); Node != nullptr; Node = Node->GetNextNode())
	{
		if (Node->GetValue().Time <= HitTime)
		{
			OlderFrame = Node->GetValue();
			if (Node->GetPrevNode())
			{
				NewerFrame = Node->GetPrevNode()->GetValue();
			}
			else
			{
				NewerFrame = OlderFrame;
			}
			bFound = true;
			break;
		}
	}

	if (!bFound)
	{
		return false;
	}
	
	float DeltaTime = NewerFrame.Time - OlderFrame.Time;
	float Alpha = (DeltaTime > 0.0f) ? (HitTime - OlderFrame.Time) / DeltaTime : 0.0f;
	
	FTransform InterpTransform;
	InterpTransform.Blend(OlderFrame.CapsuleTransform, NewerFrame.CapsuleTransform, Alpha);
	
	FTransform OriginalTransform = HitPawn->GetActorTransform();
	
	HitPawn->SetActorTransform(InterpTransform);
	
	FHitResult ConfirmHitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());

	//DrawDebugLine(GetWorld(), TraceStart, TraceEnd, FColor::Blue, false, 1.0f, 0, 1.0f);
	bool bHitConfirmed = GetWorld()->LineTraceSingleByChannel(
		ConfirmHitResult,
		TraceStart,
		TraceEnd,
		ECC_Visibility,
		QueryParams
	);
	
	bool bValidHit = (bHitConfirmed && ConfirmHitResult.GetActor() == HitPawn);
	
	if (bValidHit && bShowHistory)
	{
		DrawDebugCapsule(GetWorld(), InterpTransform.GetLocation(), 88.0f, 34.0f, InterpTransform.GetRotation(), FColor::Blue, false, 1.0f, 0, 1.5f);
	}
	
	HitPawn->SetActorTransform(OriginalTransform);

	return bValidHit;
}
