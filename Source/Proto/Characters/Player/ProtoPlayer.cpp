// Sarillo Creative Co.


#include "ProtoPlayer.h"

#include "EnhancedInputComponent.h"
#include "Components/ProtoPlayerCameraComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/ProtoPlayerSpringArmComponent.h"
#include "Core/ProtoPlayerController.h"
#include "Data/Items/ProtoWeaponData.h"
#include "GameFramework/CharacterMovementComponent.h"


AProtoPlayer::AProtoPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = DefaultWalkSpeedCrouched;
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
	EnhancedInputComponent->BindAction(Input_Ready, ETriggerEvent::Started, this, &ThisClass::ToggleReady);
	EnhancedInputComponent->BindAction(Input_QuickSave, ETriggerEvent::Started, this, &ThisClass::ToggleQuickSave);
	if (IsValid(Input_PlayerMenu))
	{
		EnhancedInputComponent->BindAction(Input_PlayerMenu, ETriggerEvent::Started, this, &ThisClass::TogglePlayerMenu);
	}
}

void AProtoPlayer::SetGameplayInputBlocked(bool bNewGameplayInputBlocked)
{
	if (bGameplayInputBlocked == bNewGameplayInputBlocked)
	{
		return;
	}

	if (bNewGameplayInputBlocked)
	{
		if (bIsAiming)
		{
			StopAiming();
		}

		StopJumping();

		if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
		{
			MovementComponent->StopMovementImmediately();
		}
	}

	bGameplayInputBlocked = bNewGameplayInputBlocked;
}

void AProtoPlayer::Move(const FInputActionValue& InputActionValue)
{
	if (bGameplayInputBlocked)
	{
		return;
	}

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
	if (bGameplayInputBlocked)
	{
		return;
	}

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
	if (bGameplayInputBlocked)
	{
		return;
	}

	UnCrouch();
	Jump();
}

void AProtoPlayer::StopJump()
{
	StopJumping();
}

void AProtoPlayer::ToggleStealth()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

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
	if (bGameplayInputBlocked)
	{
		return;
	}

	bIsAiming = true;
	StopJump();
	SpringArm->TargetArmLength = AimingTargetArmLength;
	GetCharacterMovement()->MaxWalkSpeed = AimingWalkSpeed;
}

void AProtoPlayer::StopAiming()
{
	bIsAiming = false;
	SpringArm->TargetArmLength = DefaultTargetArmLength;

	if (UProtoInventoryComponent* CharacterInventory = GetInventoryComponent())
	{
		HandleBackpackChanged(CharacterInventory->GetBackpack(), CharacterInventory->GetBackpackMax());
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	}
}

void AProtoPlayer::ToggleContact()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->ContactActor();
	}
}

void AProtoPlayer::ToggleChangeView()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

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
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (bCombatReady)
	{
		HolsterWeapon();
	}
	else
	{
		DrawWeapon();
	}
}

void AProtoPlayer::StartReady()
{
	DrawWeapon();
}

void AProtoPlayer::StopReady()
{
	HolsterWeapon();
}

void AProtoPlayer::DrawWeapon()
{
	if (bCombatReady)
	{
		return;
	}

	bCombatReady = true;
	bIsDrawingWeapon = true;
	bIsHolsteringWeapon = false;
	if (UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent())
	{
		CharacterEquipment->SetWeaponReadyVisual(true);
	}

	FTimerHandle DrawTimerHandle;
	GetWorldTimerManager().SetTimer(
		DrawTimerHandle,
		FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			bIsDrawingWeapon = false;
		}),
		DrawHolsterStateTime,
		false);
}

void AProtoPlayer::HolsterWeapon()
{
	if (!bCombatReady)
	{
		return;
	}

	StopAiming();

	bCombatReady = false;
	bIsDrawingWeapon = false;
	bIsHolsteringWeapon = true;
	if (UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent())
	{
		CharacterEquipment->SetWeaponReadyVisual(false);
	}

	FTimerHandle HolsterTimerHandle;
	GetWorldTimerManager().SetTimer(
		HolsterTimerHandle,
		FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			bIsHolsteringWeapon = false;
		}),
		DrawHolsterStateTime,
		false);
}

void AProtoPlayer::SetWeaponAnimType(EProtoPlayerWeaponAnimType NewWeaponAnimType)
{
	WeaponAnimType = NewWeaponAnimType;
}

void AProtoPlayer::HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData)
{
	SetWeaponAnimType(IsValid(NewWeaponData) ? NewWeaponData->WeaponAnimType : EProtoPlayerWeaponAnimType::Unarmed);
}

void AProtoPlayer::HandleBackpackChanged(float Backpack, float BackpackMax)
{
	if (!IsValid(GetCharacterMovement()) || bIsAiming)
	{
		return;
	}

	GetCharacterMovement()->MaxWalkSpeed = Backpack >= BackpackMax ? OverBackpackWalkSpeed : DefaultWalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = Backpack >= BackpackMax ? OverBackpackWalkSpeedCrouched : DefaultWalkSpeedCrouched;
}

void AProtoPlayer::ToggleQuickSave()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		
	}
}

void AProtoPlayer::TogglePlayerMenu()
{
	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->TogglePlayerMenu();
	}
}






