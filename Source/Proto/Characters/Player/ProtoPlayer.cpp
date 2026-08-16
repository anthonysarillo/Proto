// Sarillo Creative Co.


#include "ProtoPlayer.h"

#include "EnhancedInputComponent.h"
#include "Components/ProtoPlayerCameraComponent.h"
#include "Components/ProtoPlayerSpringArmComponent.h"
#include "Core/ProtoPlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"


AProtoPlayer::AProtoPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->MaxWalkSpeed = 480.f;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 240.f;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->bCanWalkOffLedges = true;
	GetCharacterMovement()->bCanWalkOffLedgesWhenCrouching = true;
	GetCharacterMovement()->SetCrouchedHalfHeight(60.f);
	GetCharacterMovement()->JumpZVelocity = 320.f;
	
	SpringArm = CreateDefaultSubobject<UProtoPlayerSpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;
	
	ThirdPersonCamera = CreateDefaultSubobject<UProtoPlayerCameraComponent>("ThirdPersonCamera");
	ThirdPersonCamera->SetupAttachment(SpringArm);
	ThirdPersonCamera->bUsePawnControlRotation = false;
	ThirdPersonCamera->SetAutoActivate(true);
	ThirdPersonCamera->SetFieldOfView(75.f);
	
	FirstPersonCamera = CreateDefaultSubobject<UProtoPlayerCameraComponent>("FirstPersonCamera");
	FirstPersonCamera->SetupAttachment(GetMesh(), "head");
	FirstPersonCamera->bUsePawnControlRotation = true;
	FirstPersonCamera->SetAutoActivate(false);
	FirstPersonCamera->SetFieldOfView(60.f);
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 15.f, 0.f));
	FirstPersonCamera->SetRelativeRotation(FRotator(0.f, 90.f, -90.f));
	
}

void AProtoPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void AProtoPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void AProtoPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	
	// Default
	EnhancedInputComponent->BindAction(Input_Move, ETriggerEvent::Triggered, this, &ThisClass::Move);
	EnhancedInputComponent->BindAction(Input_Look, ETriggerEvent::Triggered, this, &ThisClass::Look);
	EnhancedInputComponent->BindAction(Input_Jump, ETriggerEvent::Started, this, &ThisClass::StartJump);
	EnhancedInputComponent->BindAction(Input_Jump, ETriggerEvent::Completed, this, &ThisClass::StopJump);
	EnhancedInputComponent->BindAction(Input_Stealth, ETriggerEvent::Started, this, &ThisClass::ToggleStealth);
	EnhancedInputComponent->BindAction(Input_Aim, ETriggerEvent::Started, this, &ThisClass::StartAiming);
	EnhancedInputComponent->BindAction(Input_Aim, ETriggerEvent::Completed, this, &ThisClass::StopAiming);
	EnhancedInputComponent->BindAction(Input_Contact, ETriggerEvent::Started, this, &ThisClass::ToggleContact);
	EnhancedInputComponent->BindAction(Input_ChangeView, ETriggerEvent::Started, this, &ThisClass::ToggleChangeView);
	EnhancedInputComponent->BindAction(Input_Ready, ETriggerEvent::Triggered, this, &ThisClass::ToggleReady);
	EnhancedInputComponent->BindAction(Input_Aim, ETriggerEvent::Started, this, &ThisClass::StartReady);
	EnhancedInputComponent->BindAction(Input_Aim, ETriggerEvent::Completed, this, &ThisClass::StopReady);
	EnhancedInputComponent->BindAction(Input_Aim, ETriggerEvent::Canceled, this, &ThisClass::StopReady);
	EnhancedInputComponent->BindAction(Input_QuickSave, ETriggerEvent::Started, this, &ThisClass::ToggleQuickSave);
}

void AProtoPlayer::Move(const FInputActionValue& InputActionValue)
{
	const FVector2D Value = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);

	if (Value.X != 0.0f)
	{
		const FVector MovementDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(MovementDirection, Value.X);
	}

	if (Value.Y != 0.0f)
	{
		const FVector MovementDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(MovementDirection, Value.Y);
	}
}

void AProtoPlayer::Look(const FInputActionValue& InputActionValue)
{
	const FVector2D Value = InputActionValue.Get<FVector2D>();

	if (Value.X != 0.0f)
	{
		AddControllerYawInput(Value.X);
	}

	if (Value.Y != 0.0f)
	{
		AddControllerPitchInput(Value.Y);
	}
}

void AProtoPlayer::StartJump()
{
	UnCrouch();
	Jump();
}

void AProtoPlayer::StopJump()
{
	StopJumping();
}

void AProtoPlayer::ToggleStealth()
{
	if (IsCrouched() || GetCharacterMovement()->bWantsToCrouch)
	{
		UnCrouch();
	}
	else
	{
		Crouch();
	}
}

void AProtoPlayer::StartAiming()
{
	StopJump();
	SpringArm->TargetArmLength = AimingTargetArmLength;
	GetCharacterMovement()->MaxWalkSpeed = AimingWalkSpeed;
}

void AProtoPlayer::StopAiming()
{
	SpringArm->TargetArmLength = 270.f;
	GetCharacterMovement()->MaxWalkSpeed = 480.f;
}

void AProtoPlayer::ToggleContact()
{
	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->ContactActor();
	}
}

void AProtoPlayer::ToggleChangeView()
{
	SetFirstPersonView(!bUsingFirstPersonView);
}

void AProtoPlayer::SetFirstPersonView(bool bUseFirstPersonView)
{
	bUsingFirstPersonView = bUseFirstPersonView;

	if (IsValid(ThirdPersonCamera))
	{
		ThirdPersonCamera->SetActive(!bUsingFirstPersonView);
	}
	if (IsValid(FirstPersonCamera))
	{
		FirstPersonCamera->SetActive(bUsingFirstPersonView);
	}
}

void AProtoPlayer::ToggleReady()
{
}

void AProtoPlayer::StartReady()
{
}

void AProtoPlayer::StopReady()
{
}

void AProtoPlayer::DrawWeapon()
{
}

void AProtoPlayer::HolsterWeapon()
{
}

void AProtoPlayer::ToggleQuickSave()
{
	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		
	}
}




