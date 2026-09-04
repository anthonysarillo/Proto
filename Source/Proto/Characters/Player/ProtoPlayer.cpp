// Sarillo Creative Co.


#include "ProtoPlayer.h"

#include "EnhancedInputComponent.h"
#include "Components/ProtoLocationComponent.h"
#include "Components/ProtoAppearanceComponent.h"
#include "Components/ProtoCompassComponent.h"
#include "Components/ProtoPlayerCameraComponent.h"
#include "Components/ProtoQuestComponent.h"
#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Components/ProtoPlayerSpringArmComponent.h"
#include "Core/ProtoPlayerController.h"
#include "Core/ProtoPlayerState.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Types/ProtoWorldStatusTypes.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "AbilitySystemComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "DrawDebugHelpers.h"
#include "GAS/Abilities/Player/ProtoPlayer_Throw.h"


AProtoPlayer::AProtoPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	ThrowAbilityClass = UProtoPlayer_Throw::StaticClass();
	
	GetCharacterMovement()->MaxWalkSpeed = DefaultWalkSpeed;
	GetCharacterMovement()->MaxWalkSpeedCrouched = DefaultWalkSpeedCrouched;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->bCanWalkOffLedges = true;
	GetCharacterMovement()->bCanWalkOffLedgesWhenCrouching = true;
	GetCharacterMovement()->SetCrouchedHalfHeight(60.f);
	GetCharacterMovement()->JumpZVelocity = 320.f;
	
	QuestComponent = CreateDefaultSubobject<UProtoQuestComponent>("QuestComponent");
	LocationComponent = CreateDefaultSubobject<UProtoLocationComponent>("LocationComponent");
	AppearanceComponent = CreateDefaultSubobject<UProtoAppearanceComponent>("AppearanceComponent");
	CompassComponent = CreateDefaultSubobject<UProtoCompassComponent>("CompassComponent");

	SpringArm = CreateDefaultSubobject<UProtoPlayerSpringArmComponent>("SpringArm");
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->bUsePawnControlRotation = true;
	SpringArm->TargetArmLength = DefaultTargetArmLength;
	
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

	DeathCamera = CreateDefaultSubobject<UProtoPlayerCameraComponent>("DeathCamera");
	DeathCamera->SetupAttachment(SpringArm);
	DeathCamera->bUsePawnControlRotation = false;
	DeathCamera->SetAutoActivate(false);
	DeathCamera->SetFieldOfView(75.f);

	ConversationCamera = CreateDefaultSubobject<UProtoPlayerCameraComponent>("ConversationCamera");
	ConversationCamera->SetupAttachment(GetMesh(), "head");
	ConversationCamera->bUsePawnControlRotation = true;
	ConversationCamera->SetAutoActivate(false);
	ConversationCamera->SetFieldOfView(60.f);
	ConversationCamera->SetRelativeLocation(FVector(0.f, 15.f, 0.f));
	ConversationCamera->SetRelativeRotation(FRotator(0.f, 90.f, -90.f));
	
}

void AProtoPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent())
	{
		CharacterEquipment->OnEquipmentChanged.AddUniqueDynamic(this, &ThisClass::HandleEquipmentChanged);
	}

	OnBodyPartConditionChanged.AddUniqueDynamic(this, &ThisClass::HandleBodyPartConditionChanged);
	OnBodyPartCrippled.AddUniqueDynamic(this, &ThisClass::HandleBodyPartCrippled);
}

void AProtoPlayer::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	EnsureAttackAbilityGranted();
	EnsureReloadAbilityGranted();
	EnsureThrowAbilityGranted();

	if (AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>())
	{
		ProtoPlayerState->RefreshPlayerDerivedStats();
		if (UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			PerkComponent->OnPerksChanged.AddUniqueDynamic(this, &ThisClass::HandleEquipmentChanged);
		}
	}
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
	EnhancedInputComponent->BindAction(Input_Ready, ETriggerEvent::Started, this, &ThisClass::StartReady);
	EnhancedInputComponent->BindAction(Input_Ready, ETriggerEvent::Completed, this, &ThisClass::StopReady);
	EnhancedInputComponent->BindAction(Input_Ready, ETriggerEvent::Canceled, this, &ThisClass::StopReady);
	EnhancedInputComponent->BindAction(Input_QuickSave, ETriggerEvent::Started, this, &ThisClass::ToggleQuickSave);
	EnhancedInputComponent->BindAction(Input_QuickSlot1, ETriggerEvent::Started, this, &ThisClass::ActivateQuickSlot, 0);
	EnhancedInputComponent->BindAction(Input_QuickSlot2, ETriggerEvent::Started, this, &ThisClass::ActivateQuickSlot, 1);
	EnhancedInputComponent->BindAction(Input_QuickSlot3, ETriggerEvent::Started, this, &ThisClass::ActivateQuickSlot, 2);
	EnhancedInputComponent->BindAction(Input_QuickSlot4, ETriggerEvent::Started, this, &ThisClass::ActivateQuickSlot, 3);
	EnhancedInputComponent->BindAction(Input_Wait, ETriggerEvent::Started, this, &ThisClass::ToggleWait);
	
	// Abilities
	EnhancedInputComponent->BindAction(Input_Attack, ETriggerEvent::Started, this, &ThisClass::StartAttack);
	EnhancedInputComponent->BindAction(Input_Attack, ETriggerEvent::Completed, this, &ThisClass::StopAttack);
	EnhancedInputComponent->BindAction(Input_Attack, ETriggerEvent::Canceled, this, &ThisClass::StopAttack);
	if (Input_Throw)
	{
		EnhancedInputComponent->BindAction(Input_Throw, ETriggerEvent::Started, this, &ThisClass::StartThrow);
		EnhancedInputComponent->BindAction(Input_Throw, ETriggerEvent::Completed, this, &ThisClass::StopThrow);
		EnhancedInputComponent->BindAction(Input_Throw, ETriggerEvent::Canceled, this, &ThisClass::StopThrow);
	}
	
	// UI
	EnhancedInputComponent->BindAction(Input_PlayerMenu, ETriggerEvent::Started, this, &ThisClass::TogglePlayerMenu);
	EnhancedInputComponent->BindAction(Input_PauseMenu, ETriggerEvent::Started, this, &ThisClass::TogglePauseMenu);
}

void AProtoPlayer::Die(AActor* DeathInstigator)
{
	Super::Die(DeathInstigator);

	SetGameplayInputBlocked(true);
	SetSupplementalCamerasInactive();

	if (IsValid(ThirdPersonCamera))
	{
		ThirdPersonCamera->SetActive(false);
	}
	if (IsValid(FirstPersonCamera))
	{
		FirstPersonCamera->SetActive(false);
	}
	if (IsValid(DeathCamera))
	{
		DeathCamera->SetActive(true);
	}
}

void AProtoPlayer::SetGameplayInputBlocked(bool bNewGameplayInputBlocked)
{
	if (IsDead() && !bNewGameplayInputBlocked)
	{
		return;
	}

	if (bGameplayInputBlocked == bNewGameplayInputBlocked)
	{
		return;
	}

	if (bNewGameplayInputBlocked)
	{
		StopAttack();

		if (bIsAiming)
		{
			StopAiming();
		}

		if (bIsBlocking)
		{
			StopBlocking();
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
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetController()))
		{
			ProtoPlayerController->ClearWorldStatus(this);
		}
	}
	else
	{
		Crouch();
		if (AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetController()))
		{
			ProtoPlayerController->SetWorldStatus(
				this,
				NSLOCTEXT("ProtoPlayer", "UndetectedWorldStatus", "UNDETECTED"),
				EProtoWorldStatusType::Undetected,
				FLinearColor::White,
				10);
		}
	}
}

void AProtoPlayer::StartAiming()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (ShouldAimInputBlock())
	{
		StartBlocking();
		return;
	}

	bIsAiming = true;
	StopJump();
	if (IsValid(SpringArm))
	{
		SpringArm->SetDesiredTargetArmLength(AimingTargetArmLength);
	}
	RefreshMovementSpeeds();
}

void AProtoPlayer::StopAiming()
{
	if (bIsBlocking)
	{
		StopBlocking();
		return;
	}

	bIsAiming = false;
	if (IsValid(SpringArm))
	{
		SpringArm->SetDesiredTargetArmLength(DefaultTargetArmLength);
	}

	RefreshMovementSpeeds();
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

void AProtoPlayer::StartAttack()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	bAttackInputHeld = true;
	TryActivateAttackAbility();

	if (!ShouldUseAutomaticFire())
	{
		return;
	}

	const UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedWeaponData() : nullptr;
	const float AutomaticFireInterval = IsValid(WeaponData) ? WeaponData->GetSecondsPerAttack() : 0.f;
	if (AutomaticFireInterval <= 0.f)
	{
		return;
	}

	GetWorldTimerManager().ClearTimer(AutomaticAttackTimerHandle);
	GetWorldTimerManager().SetTimer(
		AutomaticAttackTimerHandle,
		this,
		&ThisClass::HandleAutomaticAttackTick,
		AutomaticFireInterval,
		true);
}

void AProtoPlayer::StopAttack()
{
	bAttackInputHeld = false;
	GetWorldTimerManager().ClearTimer(AutomaticAttackTimerHandle);
}

void AProtoPlayer::StartThrow()
{
	if (bGameplayInputBlocked || !bCombatReady || !bWeaponReadyAnimationPose || bIsDrawingWeapon || bIsHolsteringWeapon)
	{
		return;
	}

	const UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData)
		|| WeaponData->WeaponItemType != EProtoWeaponItemType::Explosive
		|| WeaponData->ExplosiveWeaponItemType != EProtoExplosiveWeaponItemType::Thrown)
	{
		return;
	}

	bThrowInputHeld = true;
	UpdateThrowArcPreview();

	GetWorldTimerManager().ClearTimer(ThrowPreviewTimerHandle);
	GetWorldTimerManager().SetTimer(
		ThrowPreviewTimerHandle,
		this,
		&ThisClass::UpdateThrowArcPreview,
		FMath::Max(0.01f, ThrowPreviewRefreshRate),
		true);
}

void AProtoPlayer::StopThrow()
{
	const bool bWasThrowing = bThrowInputHeld;
	bThrowInputHeld = false;
	GetWorldTimerManager().ClearTimer(ThrowPreviewTimerHandle);

	if (bWasThrowing)
	{
		TryActivateThrowAbility();
	}
}

void AProtoPlayer::TryActivateThrowAbility()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	EnsureThrowAbilityGranted();
	TSubclassOf<UGameplayAbility> ResolvedThrowAbilityClass = ThrowAbilityClass;
	if (!ResolvedThrowAbilityClass)
	{
		ResolvedThrowAbilityClass = UProtoPlayer_Throw::StaticClass();
	}

	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (IsValid(CharacterAbilitySystem))
	{
		CharacterAbilitySystem->TryActivateAbilityByClass(ResolvedThrowAbilityClass);
	}
}

void AProtoPlayer::EnsureThrowAbilityGranted()
{
	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (!IsValid(CharacterAbilitySystem))
	{
		return;
	}

	TSubclassOf<UGameplayAbility> ResolvedThrowAbilityClass = ThrowAbilityClass;
	if (!ResolvedThrowAbilityClass)
	{
		ResolvedThrowAbilityClass = UProtoPlayer_Throw::StaticClass();
	}

	if (!ResolvedThrowAbilityClass)
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : CharacterAbilitySystem->GetActivatableAbilities())
	{
		if (AbilitySpec.Ability && AbilitySpec.Ability->GetClass() == ResolvedThrowAbilityClass)
		{
			return;
		}
	}

	CharacterAbilitySystem->GiveAbility(FGameplayAbilitySpec(ResolvedThrowAbilityClass, 1));
}

void AProtoPlayer::UpdateThrowArcPreview()
{
	if (!bDrawThrowPreview || !bThrowInputHeld)
	{
		return;
	}

	const UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedWeaponData() : nullptr;
	UWorld* World = GetWorld();
	AController* PlayerController = GetController();
	if (!IsValid(World) || !IsValid(PlayerController) || !IsValid(WeaponData))
	{
		return;
	}

	FVector ViewLocation = FVector::ZeroVector;
	FRotator ViewRotation = FRotator::ZeroRotator;
	PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector StartLocation = ViewLocation + ViewRotation.Vector() * WeaponData->ThrowSpawnDistance;
	const FVector LaunchVelocity = GetThrowLaunchVelocity(WeaponData);
	const FVector Gravity(0.f, 0.f, World->GetGravityZ());
	const float StepTime = FMath::Max(0.01f, WeaponData->ThrowPreviewStepTime);
	const float PreviewDuration = FMath::Max(StepTime, WeaponData->ThrowPreviewDuration);

	FVector PreviousLocation = StartLocation;
	for (float Time = StepTime; Time <= PreviewDuration + KINDA_SMALL_NUMBER; Time += StepTime)
	{
		const FVector CurrentLocation = StartLocation + LaunchVelocity * Time + 0.5f * Gravity * Time * Time;
		DrawDebugLine(World, PreviousLocation, CurrentLocation, FColor::Green, false, ThrowPreviewRefreshRate + 0.01f, 0, 2.f);
		PreviousLocation = CurrentLocation;
	}
}

FVector AProtoPlayer::GetThrowLaunchVelocity(const UProtoWeaponData* WeaponData) const
{
	if (!IsValid(WeaponData))
	{
		return FVector::ZeroVector;
	}

	FVector ViewLocation = FVector::ZeroVector;
	FRotator ViewRotation = FRotator::ZeroRotator;
	if (const AController* PlayerController = GetController())
	{
		PlayerController->GetPlayerViewPoint(ViewLocation, ViewRotation);
	}

	float VelocityMultiplier = 1.f;
	if (const AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>())
	{
		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			VelocityMultiplier = PerkComponent->GetThrowableExplosiveVelocityMultiplier();
		}
	}

	return ViewRotation.Vector() * WeaponData->ThrowVelocity * FMath::Max(0.f, VelocityMultiplier)
		+ FVector::UpVector * WeaponData->ThrowUpwardVelocity;
}

void AProtoPlayer::SetThrowingAnimationState(bool bNewIsThrowing, float StateTime)
{
	bIsThrowing = bNewIsThrowing;
	GetWorldTimerManager().ClearTimer(ThrowAnimationStateTimerHandle);

	if (bNewIsThrowing && StateTime > 0.f)
	{
		GetWorldTimerManager().SetTimer(
			ThrowAnimationStateTimerHandle,
			[this]()
			{
				bIsThrowing = false;
			},
			StateTime,
			false);
	}
}

void AProtoPlayer::TryActivateAttackAbility()
{
	if (bGameplayInputBlocked || !AttackAbilityClass)
	{
		return;
	}

	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (!IsValid(CharacterAbilitySystem))
	{
		return;
	}

	CharacterAbilitySystem->TryActivateAbilityByClass(AttackAbilityClass);
}

void AProtoPlayer::HandleAutomaticAttackTick()
{
	if (!bAttackInputHeld || !ShouldUseAutomaticFire())
	{
		StopAttack();
		return;
	}

	TryActivateAttackAbility();
}

bool AProtoPlayer::ShouldUseAutomaticFire() const
{
	if (bGameplayInputBlocked || !bCombatReady || !bWeaponReadyAnimationPose || bIsDrawingWeapon || bIsHolsteringWeapon)
	{
		return false;
	}

	const UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData) || !WeaponData->bAutomaticFire || !WeaponData->UsesAmmo())
	{
		return false;
	}

	return WeaponData->WeaponItemType == EProtoWeaponItemType::Pistol
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Rifle
		|| WeaponData->WeaponItemType == EProtoWeaponItemType::Shotgun;
}

void AProtoPlayer::EnsureAttackAbilityGranted()
{
	if (!AttackAbilityClass)
	{
		return;
	}

	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (!IsValid(CharacterAbilitySystem))
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : CharacterAbilitySystem->GetActivatableAbilities())
	{
		if (AbilitySpec.Ability && AbilitySpec.Ability->GetClass() == AttackAbilityClass)
		{
			return;
		}
	}

	CharacterAbilitySystem->GiveAbility(FGameplayAbilitySpec(AttackAbilityClass, 1));
}

void AProtoPlayer::StartReload()
{
	TryStartReload();
}

bool AProtoPlayer::TryStartReload()
{
	if (bGameplayInputBlocked || !ReloadAbilityClass)
	{
		return false;
	}

	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (!IsValid(CharacterAbilitySystem))
	{
		return false;
	}

	return CharacterAbilitySystem->TryActivateAbilityByClass(ReloadAbilityClass);
}

void AProtoPlayer::EnsureReloadAbilityGranted()
{
	if (!ReloadAbilityClass)
	{
		return;
	}

	UAbilitySystemComponent* CharacterAbilitySystem = GetAbilitySystemComponent();
	if (!IsValid(CharacterAbilitySystem))
	{
		return;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : CharacterAbilitySystem->GetActivatableAbilities())
	{
		if (AbilitySpec.Ability && AbilitySpec.Ability->GetClass() == ReloadAbilityClass)
		{
			return;
		}
	}

	CharacterAbilitySystem->GiveAbility(FGameplayAbilitySpec(ReloadAbilityClass, 1));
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
	if (IsDead())
	{
		return;
	}

	bUsingFirstPersonView = bUseFirstPersonView;
	RestoreGameplayCamera();
}

void AProtoPlayer::SetConversationCameraActive(bool bUseConversationCamera)
{
	if (IsDead())
	{
		return;
	}

	if (!bUseConversationCamera)
	{
		SetPlayerMeshHiddenForConversation(false);
		RestoreGameplayCamera();
		return;
	}

	if (IsValid(ThirdPersonCamera))
	{
		ThirdPersonCamera->SetActive(false);
	}
	if (IsValid(FirstPersonCamera))
	{
		FirstPersonCamera->SetActive(false);
	}

	SetSupplementalCamerasInactive();

	if (IsValid(ConversationCamera))
	{
		ConversationCamera->SetActive(true);
	}

	SetPlayerMeshHiddenForConversation(true);
}

void AProtoPlayer::RestoreGameplayCamera()
{
	if (IsDead())
	{
		return;
	}

	SetSupplementalCamerasInactive();
	SetPlayerMeshHiddenForConversation(false);

	if (IsValid(ThirdPersonCamera))
	{
		ThirdPersonCamera->SetActive(!bUsingFirstPersonView);
	}
	if (IsValid(FirstPersonCamera))
	{
		FirstPersonCamera->SetActive(bUsingFirstPersonView);
	}
}

void AProtoPlayer::SetPlayerMeshHiddenForConversation(bool bHiddenForConversation)
{
	USkeletalMeshComponent* PlayerMesh = GetMesh();
	if (!IsValid(PlayerMesh))
	{
		return;
	}

	if (bHiddenForConversation)
	{
		if (!bConversationMeshHiddenApplied)
		{
			bPlayerMeshWasHiddenBeforeConversation = PlayerMesh->bHiddenInGame;
			bConversationMeshHiddenApplied = true;
		}

		PlayerMesh->SetHiddenInGame(true, false);
		return;
	}

	if (!bConversationMeshHiddenApplied)
	{
		return;
	}

	PlayerMesh->SetHiddenInGame(bPlayerMeshWasHiddenBeforeConversation, false);
	bConversationMeshHiddenApplied = false;
}

void AProtoPlayer::SetSupplementalCamerasInactive()
{
	if (IsValid(DeathCamera))
	{
		DeathCamera->SetActive(false);
	}
	if (IsValid(ConversationCamera))
	{
		ConversationCamera->SetActive(false);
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
	if (bGameplayInputBlocked || GetWorldTimerManager().IsTimerActive(ReadyHoldTimerHandle))
	{
		return;
	}

	bReadyHoldCompleted = false;

	if (ReadyHoldTime <= 0.f)
	{
		CompleteReadyHold();
		return;
	}

	GetWorldTimerManager().SetTimer(
		ReadyHoldTimerHandle,
		this,
		&ThisClass::CompleteReadyHold,
		ReadyHoldTime,
		false);
}

void AProtoPlayer::StopReady()
{
	const bool bReadyHoldWasActive = GetWorldTimerManager().IsTimerActive(ReadyHoldTimerHandle);
	GetWorldTimerManager().ClearTimer(ReadyHoldTimerHandle);

	if (!bReadyHoldCompleted && bReadyHoldWasActive && bCombatReady && !bIsDrawingWeapon && !bIsHolsteringWeapon)
	{
		TryStartReload();
	}
}

void AProtoPlayer::CompleteReadyHold()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	bReadyHoldCompleted = true;
	ToggleReady();
}

void AProtoPlayer::DrawWeapon()
{
	if (bCombatReady || bIsDrawingWeapon || bIsHolsteringWeapon)
	{
		return;
	}

	bCombatReady = true;
	bIsDrawingWeapon = true;
	bIsHolsteringWeapon = false;
	OnCombatReadyChanged.Broadcast(bCombatReady);

	const float DrawTime = PlayDrawHolsterMontage(true);
	GetWorldTimerManager().ClearTimer(DrawHolsterTimerHandle);
	GetWorldTimerManager().SetTimer(
		DrawHolsterTimerHandle,
		this,
		&ThisClass::FinishDrawWeapon,
		DrawTime,
		false);
}

void AProtoPlayer::HolsterWeapon()
{
	if (!bCombatReady || bIsDrawingWeapon || bIsHolsteringWeapon)
	{
		return;
	}

	StopAiming();

	bCombatReady = false;
	bIsDrawingWeapon = false;
	bIsHolsteringWeapon = true;
	OnCombatReadyChanged.Broadcast(bCombatReady);

	const float HolsterTime = PlayDrawHolsterMontage(false);
	GetWorldTimerManager().ClearTimer(DrawHolsterTimerHandle);
	GetWorldTimerManager().SetTimer(
		DrawHolsterTimerHandle,
		this,
		&ThisClass::FinishHolsterWeapon,
		HolsterTime,
		false);
}

float AProtoPlayer::PlayDrawHolsterMontage(bool bDrawing)
{
	UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoWeaponData* WeaponData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedWeaponData() : nullptr;
	if (!IsValid(WeaponData) || !IsValid(WeaponData->DrawWeaponMontage) || !IsValid(GetMesh()))
	{
		UE_LOG(LogTemp, Warning, TEXT("Draw/holster montage skipped: Weapon=%s Montage=%s Mesh=%s."),
			*GetNameSafe(WeaponData),
			IsValid(WeaponData) ? *GetNameSafe(WeaponData->DrawWeaponMontage) : TEXT("None"),
			*GetNameSafe(GetMesh()));
		return DrawHolsterStateTime;
	}

	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (!IsValid(AnimInstance))
	{
		UE_LOG(LogTemp, Warning, TEXT("Draw/holster montage skipped: %s has no anim instance."), *GetNameSafe(this));
		return DrawHolsterStateTime;
	}

	UAnimMontage* MontageToPlay = WeaponData->DrawWeaponMontage;
	float PlayRate = FMath::Max(0.01f, WeaponData->DrawWeaponMontagePlayRate);
	float StartPosition = 0.f;
	float SignedPlayRate = PlayRate;
	bool bUsingReverseFallback = false;
	const AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>();
	const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
	const float ReadyHolsterPlayRateMultiplier = IsValid(PerkComponent) ? PerkComponent->GetReadyHolsterMontagePlayRateMultiplier() : 1.f;

	if (!bDrawing)
	{
		if (IsValid(WeaponData->HolsterWeaponMontage))
		{
			MontageToPlay = WeaponData->HolsterWeaponMontage;
			PlayRate = FMath::Max(0.01f, WeaponData->HolsterWeaponMontagePlayRate);
			SignedPlayRate = PlayRate;
		}
		else
		{
			const float MontageLength = MontageToPlay->GetPlayLength();
			StartPosition = FMath::Max(0.f, MontageLength - KINDA_SMALL_NUMBER);
			SignedPlayRate = -PlayRate;
			bUsingReverseFallback = true;
		}
	}

	PlayRate *= FMath::Max(0.01f, ReadyHolsterPlayRateMultiplier);
	SignedPlayRate = FMath::Sign(SignedPlayRate) * PlayRate;

	const float MontageDuration = AnimInstance->Montage_Play(
		MontageToPlay,
		SignedPlayRate,
		EMontagePlayReturnType::Duration,
		StartPosition);

	UE_LOG(LogTemp, Log, TEXT("Draw/holster montage play requested: Character=%s Weapon=%s Montage=%s State=%s PlayRate=%.2f Start=%.3f Duration=%.3f ReverseFallback=%s."),
		*GetNameSafe(this),
		*GetNameSafe(WeaponData),
		*GetNameSafe(MontageToPlay),
		bDrawing ? TEXT("Draw") : TEXT("Holster"),
		SignedPlayRate,
		StartPosition,
		MontageDuration,
		bUsingReverseFallback ? TEXT("true") : TEXT("false"));

	const float AbsoluteMontageDuration = FMath::Abs(MontageDuration);
	return AbsoluteMontageDuration > 0.f ? AbsoluteMontageDuration : DrawHolsterStateTime;
}

void AProtoPlayer::FinishDrawWeapon()
{
	bIsDrawingWeapon = false;
	bIsHolsteringWeapon = false;
	SetWeaponReadyAnimationPose(true);

	if (UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent())
	{
		// Fallback for weapons/montages that do not have an attach notify yet.
		CharacterEquipment->SetWeaponReadyVisual(true);
	}
}

void AProtoPlayer::StartBlocking()
{
	if (bGameplayInputBlocked || !ShouldAimInputBlock())
	{
		return;
	}

	bIsBlocking = true;
	bIsAiming = false;
	StopJump();

	if (IsValid(SpringArm))
	{
		SpringArm->SetDesiredTargetArmLength(DefaultTargetArmLength);
	}

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		RefreshMovementSpeeds();
	}
}

void AProtoPlayer::StopBlocking()
{
	bIsBlocking = false;
	RefreshMovementSpeeds();
}

bool AProtoPlayer::ShouldAimInputBlock() const
{
	if (!bCombatReady || !bWeaponReadyAnimationPose)
	{
		return false;
	}

	return WeaponAnimType == EProtoPlayerWeaponAnimType::Fists
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::OneHandedMelee
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::TwoHandedMelee;
}

bool AProtoPlayer::ShouldAimInputWeaponAim() const
{
	if (!bCombatReady || !bWeaponReadyAnimationPose)
	{
		return false;
	}

	return WeaponAnimType == EProtoPlayerWeaponAnimType::Pistol
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::Rifle
		|| WeaponAnimType == EProtoPlayerWeaponAnimType::Shotgun;
}

void AProtoPlayer::FinishHolsterWeapon()
{
	bIsDrawingWeapon = false;
	bIsHolsteringWeapon = false;
	SetWeaponReadyAnimationPose(false);

	if (UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent())
	{
		// Fallback for weapons/montages that do not have an attach notify yet.
		CharacterEquipment->SetWeaponReadyVisual(false);
	}
}

void AProtoPlayer::SetWeaponAnimType(EProtoPlayerWeaponAnimType NewWeaponAnimType)
{
	WeaponAnimType = NewWeaponAnimType;
}

void AProtoPlayer::SetWeaponReadyAnimationPose(bool bNewWeaponReadyAnimationPose)
{
	bWeaponReadyAnimationPose = bNewWeaponReadyAnimationPose;
}

void AProtoPlayer::HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData)
{
	SetWeaponAnimType(IsValid(NewWeaponData) ? NewWeaponData->WeaponAnimType : EProtoPlayerWeaponAnimType::Unarmed);
}

void AProtoPlayer::HandleBackpackChanged(float Backpack, float BackpackMax)
{
	CurrentBackpack = FMath::Max(0.f, Backpack);
	CurrentBackpackMax = FMath::Max(0.f, BackpackMax);
	RefreshMovementSpeeds();
}

void AProtoPlayer::HandleConditionChanged(float NewConditionMovementSpeedMultiplier)
{
	ConditionMovementSpeedMultiplier = FMath::Clamp(NewConditionMovementSpeedMultiplier, 0.f, 1.f);
	RefreshMovementSpeeds();
}

void AProtoPlayer::HandleBodyPartConditionChanged(AProtoCharacter* ChangedCharacter, EProtoBodyPart BodyPart, float NewCondition)
{
	if (ChangedCharacter != this)
	{
		return;
	}

	if (BodyPart == EProtoBodyPart::LeftLeg || BodyPart == EProtoBodyPart::RightLeg)
	{
		RefreshMovementSpeeds();
	}
}

void AProtoPlayer::HandleBodyPartCrippled(AProtoCharacter* DamagedCharacter, EProtoBodyPart BodyPart, AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult)
{
	if (DamagedCharacter != this)
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->QueueGameplayPopupMessage(FText::Format(
			NSLOCTEXT("ProtoPlayer", "PlayerBodyPartCrippledFormat", "Your {0} is crippled"),
			GetBodyPartDisplayName(BodyPart)));
	}
}

void AProtoPlayer::HandleEquipmentChanged()
{
	RefreshMovementSpeeds();
}

void AProtoPlayer::RefreshMovementSpeeds()
{
	UCharacterMovementComponent* MovementComponent = GetCharacterMovement();
	if (!IsValid(MovementComponent))
	{
		return;
	}

	const bool bOverBackpack = CurrentBackpackMax > 0.f && CurrentBackpack >= CurrentBackpackMax;
	float WalkSpeed = bOverBackpack ? OverBackpackWalkSpeed : DefaultWalkSpeed;
	float CrouchedWalkSpeed = bOverBackpack ? OverBackpackWalkSpeedCrouched : DefaultWalkSpeedCrouched;

	if (bIsBlocking)
	{
		WalkSpeed = BlockingWalkSpeed;
		CrouchedWalkSpeed = FMath::Min(CrouchedWalkSpeed, BlockingWalkSpeed);
	}
	else if (bIsAiming)
	{
		WalkSpeed = AimingWalkSpeed;
		CrouchedWalkSpeed = FMath::Min(CrouchedWalkSpeed, AimingWalkSpeed);
	}

	float ArmorPerkMovementMultiplier = 1.f;
	const UProtoEquipmentComponent* CharacterEquipment = GetEquipmentComponent();
	const UProtoArmorData* BodyArmorData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedBodyArmorData() : nullptr;
	const UProtoArmorData* FullBodyArmorData = IsValid(CharacterEquipment) ? CharacterEquipment->GetEquippedFullBodyArmorData() : nullptr;
	const bool bNoBodyArmor = !IsValid(BodyArmorData) && !IsValid(FullBodyArmorData);
	const bool bWearingLightBodyArmor =
		(IsValid(BodyArmorData) && BodyArmorData->BodyArmorType == EProtoBodyArmorType::Light)
		|| (IsValid(FullBodyArmorData) && FullBodyArmorData->BodyArmorType == EProtoBodyArmorType::Light);

	if (bNoBodyArmor || bWearingLightBodyArmor)
	{
		const AProtoPlayerState* ProtoPlayerState = GetPlayerState<AProtoPlayerState>();
		const UProtoPerkComponent* PerkComponent = IsValid(ProtoPlayerState) ? ProtoPlayerState->GetPerkComponent() : nullptr;
		ArmorPerkMovementMultiplier = IsValid(PerkComponent) ? PerkComponent->GetLightArmorOrNoArmorMovementSpeedMultiplier() : 1.f;
	}

	const float FinalMovementMultiplier =
		ConditionMovementSpeedMultiplier
		* FMath::Max(0.f, ArmorPerkMovementMultiplier)
		* GetBodyPartMovementSpeedMultiplier();
	MovementComponent->MaxWalkSpeed = WalkSpeed * FinalMovementMultiplier;
	MovementComponent->MaxWalkSpeedCrouched = CrouchedWalkSpeed * FinalMovementMultiplier;
}

void AProtoPlayer::ToggleQuickSave()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->QuickSaveGame();
	}
}

void AProtoPlayer::ActivateQuickSlot(int32 SlotIndex)
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (UProtoInventoryComponent* ProtoInventoryComponent = GetInventoryComponent())
	{
		ProtoInventoryComponent->ActivateQuickSlot(SlotIndex);
	}
}

void AProtoPlayer::ToggleWait()
{
	if (bGameplayInputBlocked)
	{
		return;
	}

	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->ShowWaitMenuPopup();
	}
}

void AProtoPlayer::TogglePlayerMenu()
{
	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->TogglePlayerMenu();
	}
}

void AProtoPlayer::TogglePauseMenu()
{
	if (AProtoPlayerController* ProtoPlayerController = GetProtoPlayerController())
	{
		ProtoPlayerController->TogglePauseMenu();
	}
}






