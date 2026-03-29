// Copyright Epic Games, Inc. All Rights Reserved.

#include "TP_MultiCharacter.h"
#include "Engine/LocalPlayer.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "TP_Multi.h"
#include "Subsystems/MultiplayerGameInstance.h"
#include "Subsystems/MultiPlayerState.h"

class UMultiplayerGameInstance;
class AMultiPlayerState;

ATP_MultiCharacter::ATP_MultiCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}

void ATP_MultiCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATP_MultiCharacter::Move);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ATP_MultiCharacter::Look);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATP_MultiCharacter::Look);
		
		EnhancedInputComponent->BindAction(AutoMoveAction, ETriggerEvent::Started, this, &ATP_MultiCharacter::ToggleAutoMove);
	
	}
	else
	{
		UE_LOG(LogTP_Multi, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void ATP_MultiCharacter::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void ATP_MultiCharacter::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void ATP_MultiCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void ATP_MultiCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ATP_MultiCharacter::DoJumpStart()
{
	// signal the character to jump
	Jump();
}

void ATP_MultiCharacter::DoJumpEnd()
{
	// signal the character to stop jumping
	StopJumping();
}

void ATP_MultiCharacter::UpdateSkinColor(FLinearColor NewColor)
{
	if (GetMesh())
	{
		UMaterialInstanceDynamic* DynMaterial = GetMesh()->CreateAndSetMaterialInstanceDynamic(0);
		if (DynMaterial)
		{
			DynMaterial->SetVectorParameterValue(FName("Paint Tint"), NewColor);
		}
	}
}

void ATP_MultiCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	if (AMultiPlayerState * MPS = GetPlayerState<AMultiPlayerState>())
	{
		MPS->OnRep_SkinColor();
	}
}

void ATP_MultiCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	AMultiPlayerState* MyPS = GetPlayerState<AMultiPlayerState>();
	if (MyPS)
	{
		if (MyPS->SkinColor != FLinearColor(-1.0f, -1.0f, -1.0f, -1.0f))
		{
			UpdateSkinColor(MyPS->SkinColor);
		}
	}
}

void ATP_MultiCharacter::ToggleAutoMove()
{
	bIsAutoMoving = !bIsAutoMoving;

	if (bIsAutoMoving)
	{
		bAutoMovingForward = true;
		AutoMoveAccumulatedDistance = 0.0f;
		LastTickLocation = GetActorLocation();
		AutoMoveDirection = GetActorForwardVector();
	}
}

void ATP_MultiCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsAutoMoving)
	{
		FVector CurrentLocation = GetActorLocation();
		float DistanceMoved = FVector::Dist(CurrentLocation, LastTickLocation);
		AutoMoveAccumulatedDistance += DistanceMoved;
		LastTickLocation = CurrentLocation;
		
		if (AutoMoveAccumulatedDistance >= 1000.0f)
		{
			bAutoMovingForward = !bAutoMovingForward;
			AutoMoveAccumulatedDistance = 0.0f;
		}
		
		float DirectionScale = bAutoMovingForward ? 1.0f : -1.0f;
		AddMovementInput(AutoMoveDirection, DirectionScale);
	}
}