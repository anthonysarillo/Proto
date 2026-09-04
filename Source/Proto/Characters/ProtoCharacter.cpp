// Sarillo Creative Co.


#include "ProtoCharacter.h"

#include "Components/ProtoBehaviorComponent.h"
#include "Components/ProtoEquipmentComponent.h"
#include "Components/ProtoInventoryComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/World/ProtoTribeData.h"
#include "Data/Crime/ProtoCrimeData.h"
#include "Data/Events/ProtoEventData.h"
#include "Data/Items/ProtoArmorData.h"
#include "Data/Items/ProtoWeaponData.h"
#include "Characters/Player/Components/ProtoEventComponent.h"
#include "FunctionLibraries/ProtoCrimeFunctionLibrary.h"
#include "GAS/ProtoAbilitySystemComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/Components/ProtoChallengeComponent.h"
#include "Player/Components/ProtoProgressionComponent.h"
#include "Player/Core/ProtoPlayerController.h"
#include "Player/Core/ProtoPlayerState.h"
#include "Subsystems/ProtoWorldRegistrySubsystem.h"

namespace
{
FGameplayTag ResolveDeathEnemyCrimeOwnerTribe(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return FGameplayTag();
	}

	if (EnemyData->TribeTag.IsValid())
	{
		return EnemyData->TribeTag;
	}

	if (IsValid(EnemyData->TribeData.Get()) && EnemyData->TribeData->TribeTag.IsValid())
	{
		return EnemyData->TribeData->TribeTag;
	}

	if (IsValid(EnemyData->CrimeData))
	{
		if (EnemyData->CrimeData->OwnerTribe.IsValid())
		{
			return EnemyData->CrimeData->OwnerTribe;
		}

		if (IsValid(EnemyData->CrimeData->OwnerTribeData.Get()))
		{
			return EnemyData->CrimeData->OwnerTribeData->TribeTag;
		}
	}

	return FGameplayTag();
}

UProtoEventData* ResolveDeathWitnessedMurderEvent(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return nullptr;
	}

	if (IsValid(EnemyData->WitnessedMurderEvent.Get()))
	{
		return EnemyData->WitnessedMurderEvent.Get();
	}

	if (IsValid(EnemyData->CrimeData) && IsValid(EnemyData->CrimeData->WitnessedMurderEvent))
	{
		return EnemyData->CrimeData->WitnessedMurderEvent.Get();
	}

	return EnemyData->EventToRecordWhenKilledByPlayer.Get();
}

UProtoEventData* ResolveDeathUnwitnessedMurderEvent(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData))
	{
		return nullptr;
	}

	if (IsValid(EnemyData->UnwitnessedMurderEvent.Get()))
	{
		return EnemyData->UnwitnessedMurderEvent.Get();
	}

	return IsValid(EnemyData->CrimeData) ? EnemyData->CrimeData->UnwitnessedMurderEvent.Get() : nullptr;
}
}

AProtoCharacter::AProtoCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCapsuleComponent()->InitCapsuleSize(40.f, 90.f);
	
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	EquipmentComponent = CreateDefaultSubobject<UProtoEquipmentComponent>("EquipmentComponent");
	InventoryComponent = CreateDefaultSubobject<UProtoInventoryComponent>("InventoryComponent");
	BehaviorComponent = CreateDefaultSubobject<UProtoBehaviorComponent>("BehaviorComponent");
	
	AbilitySystemComponent = CreateDefaultSubobject<UProtoAbilitySystemComponent>("AbilitySystemComponent");
	AttributeSet = CreateDefaultSubobject<UProtoAttributeSet>("AttributeSet");

	InitializeBodyPartConditions();
}

void AProtoCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	if (!IsValid(AbilitySystemComponent)) return;
	
	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	if (IsValid(AttributeSet))
	{
		AbilitySystemComponent->AddAttributeSetSubobject(AttributeSet.Get());
	}

	BindDeathDelegates();
}

void AProtoCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	GiveAbilities();
}

void AProtoCharacter::BeginPlay()
{
	Super::BeginPlay();

	InitializeBodyPartConditions();

	if (UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr)
	{
		RegistrySubsystem->RegisterCharacter(this);
	}
}

void AProtoCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UProtoWorldRegistrySubsystem* RegistrySubsystem = GetWorld() ? GetWorld()->GetSubsystem<UProtoWorldRegistrySubsystem>() : nullptr)
	{
		RegistrySubsystem->UnregisterCharacter(this);
	}

	UnbindDeathDelegates();
	Super::EndPlay(EndPlayReason);
}

UAbilitySystemComponent* AProtoCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

AProtoPlayerController* AProtoCharacter::GetProtoPlayerController() const
{
	return Cast<AProtoPlayerController>(GetController());
}

void AProtoCharacter::Die(AActor* DeathInstigator)
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;
	if (!IsValid(DeathInstigator))
	{
		DeathInstigator = LastDamageSource.Get();
	}

	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->CancelAllAbilities();
		AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), 0.f);
	}

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->StopMovementImmediately();
		MovementComponent->DisableMovement();
	}

	if (Controller)
	{
		Controller->StopMovement();
	}

	const UProtoEnemyData* EnemyData = GetCombatEnemyData();
	if (!IsValid(EnemyData) || EnemyData->bCanRagdoll)
	{
		ApplyDeathRagdollImpulse(IsValid(EnemyData) ? EnemyData->DeathImpulseMultiplier : 1.f);
	}
	else
	{
		ApplyNonRagdollDeathPose();
	}

	ScheduleCorpseCleanup(EnemyData);

	OnDied.Broadcast(this);

	UE_LOG(LogTemp, Log, TEXT("%s died. Instigator=%s."), *GetNameSafe(this), *GetNameSafe(DeathInstigator));
}

void AProtoCharacter::RecordLastDamageSource(AActor* DamageSource, UProtoWeaponData* DamageWeaponData)
{
	LastDamageSource = DamageSource;
	LastDamageWeaponData = DamageWeaponData;
}

void AProtoCharacter::RecordLastDamageImpact(const FVector& ImpactPoint, const FVector& ImpulseDirection, FName HitBoneName, float ImpulseStrength)
{
	LastDamageImpactPoint = ImpactPoint;
	LastDamageImpulseDirection = ImpulseDirection.GetSafeNormal();
	LastDamageHitBoneName = HitBoneName;
	LastDamageImpulseStrength = FMath::Max(0.f, ImpulseStrength);
	bHasLastDamageImpact = true;
}

void AProtoCharacter::NotifyDamageTaken(AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult)
{
	RecordLastDamageSource(DamageSource, DamageWeaponData);
	OnDamageTaken.Broadcast(this, DamageSource, DamageWeaponData, DamageResult);

	if (DamageResult.bCriticalHit)
	{
		OnCriticalHitTaken.Broadcast(this, DamageSource, DamageWeaponData, DamageResult);
	}
}

bool AProtoCharacter::ApplyBodyPartDamage(EProtoBodyPart BodyPart, float DamageAmount, AActor* DamageSource, UProtoWeaponData* DamageWeaponData, const FProtoDamageResult& DamageResult)
{
	if (BodyPart == EProtoBodyPart::None || DamageAmount <= 0.f || IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();

	const float CurrentCondition = GetBodyPartCondition(BodyPart);
	const float NewCondition = FMath::Clamp(CurrentCondition - (DamageAmount * FMath::Max(0.f, BodyPartDamageMultiplier)), 0.f, MaxBodyPartCondition);
	BodyPartConditions.FindOrAdd(BodyPart) = NewCondition;

	const bool bNewlyCrippled = NewCondition <= 0.f && !CrippledBodyParts.Contains(BodyPart);
	if (bNewlyCrippled)
	{
		CrippledBodyParts.Add(BodyPart);
	}

	OnBodyPartConditionChanged.Broadcast(this, BodyPart, NewCondition);

	if (bNewlyCrippled)
	{
		OnBodyPartCrippled.Broadcast(this, BodyPart, DamageSource, DamageWeaponData, DamageResult);
	}

	return bNewlyCrippled;
}

bool AProtoCharacter::RestoreBodyPartCondition(EProtoBodyPart BodyPart, float RestoreAmount)
{
	if (BodyPart == EProtoBodyPart::None || RestoreAmount <= 0.f || IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();
	if (CrippledBodyParts.Contains(BodyPart))
	{
		return false;
	}

	const float CurrentCondition = GetBodyPartCondition(BodyPart);
	const float NewCondition = FMath::Clamp(CurrentCondition + RestoreAmount, 0.f, MaxBodyPartCondition);
	if (FMath::IsNearlyEqual(CurrentCondition, NewCondition))
	{
		return false;
	}

	BodyPartConditions.FindOrAdd(BodyPart) = NewCondition;
	OnBodyPartConditionChanged.Broadcast(this, BodyPart, NewCondition);
	return true;
}

bool AProtoCharacter::RestoreAllBodyPartConditions(float RestoreAmount)
{
	if (RestoreAmount <= 0.f || IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();

	bool bRestoredAny = false;
	static constexpr EProtoBodyPart BodyParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};

	for (const EProtoBodyPart BodyPart : BodyParts)
	{
		bRestoredAny |= RestoreBodyPartCondition(BodyPart, RestoreAmount);
	}

	return bRestoredAny;
}

bool AProtoCharacter::RestoreAllBodyPartConditionsToFull()
{
	if (IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();

	bool bRestoredAny = false;
	static constexpr EProtoBodyPart BodyParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};

	for (const EProtoBodyPart BodyPart : BodyParts)
	{
		const float CurrentCondition = GetBodyPartCondition(BodyPart);
		const bool bWasCrippled = CrippledBodyParts.Contains(BodyPart);
		if (!FMath::IsNearlyEqual(CurrentCondition, MaxBodyPartCondition) || bWasCrippled)
		{
			BodyPartConditions.FindOrAdd(BodyPart) = MaxBodyPartCondition;
			CrippledBodyParts.Remove(BodyPart);
			OnBodyPartConditionChanged.Broadcast(this, BodyPart, MaxBodyPartCondition);
			bRestoredAny = true;
		}
	}

	return bRestoredAny;
}

bool AProtoCharacter::UncrippleBodyPart(EProtoBodyPart BodyPart)
{
	if (BodyPart == EProtoBodyPart::None || IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();
	if (!CrippledBodyParts.Contains(BodyPart))
	{
		return false;
	}

	CrippledBodyParts.Remove(BodyPart);
	const float NewCondition = FMath::Max(1.f, GetBodyPartCondition(BodyPart));
	BodyPartConditions.FindOrAdd(BodyPart) = NewCondition;
	OnBodyPartConditionChanged.Broadcast(this, BodyPart, NewCondition);
	return true;
}

bool AProtoCharacter::UncrippleAllBodyParts()
{
	if (IsDead())
	{
		return false;
	}

	InitializeBodyPartConditions();

	bool bUncrippledAny = false;
	static constexpr EProtoBodyPart BodyParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};

	for (const EProtoBodyPart BodyPart : BodyParts)
	{
		bUncrippledAny |= UncrippleBodyPart(BodyPart);
	}

	return bUncrippledAny;
}

float AProtoCharacter::GetBodyPartCondition(EProtoBodyPart BodyPart) const
{
	if (BodyPart == EProtoBodyPart::None)
	{
		return 0.f;
	}

	if (const float* Condition = BodyPartConditions.Find(BodyPart))
	{
		return *Condition;
	}

	return MaxBodyPartCondition;
}

float AProtoCharacter::GetBodyPartConditionPercent(EProtoBodyPart BodyPart) const
{
	return MaxBodyPartCondition > 0.f
		? FMath::Clamp(GetBodyPartCondition(BodyPart) / MaxBodyPartCondition, 0.f, 1.f)
		: 0.f;
}

bool AProtoCharacter::IsBodyPartCrippled(EProtoBodyPart BodyPart) const
{
	return CrippledBodyParts.Contains(BodyPart);
}

bool AProtoCharacter::HasCrippledLeg() const
{
	return IsBodyPartCrippled(EProtoBodyPart::LeftLeg) || IsBodyPartCrippled(EProtoBodyPart::RightLeg);
}

bool AProtoCharacter::HasCrippledArm() const
{
	return IsBodyPartCrippled(EProtoBodyPart::LeftArm) || IsBodyPartCrippled(EProtoBodyPart::RightArm);
}

float AProtoCharacter::GetBodyPartMovementSpeedMultiplier() const
{
	const bool bLeftLegCrippled = IsBodyPartCrippled(EProtoBodyPart::LeftLeg);
	const bool bRightLegCrippled = IsBodyPartCrippled(EProtoBodyPart::RightLeg);
	if (bLeftLegCrippled && bRightLegCrippled)
	{
		return FMath::Clamp(BothCrippledLegsMovementSpeedMultiplier, 0.f, 1.f);
	}

	if (bLeftLegCrippled || bRightLegCrippled)
	{
		return FMath::Clamp(OneCrippledLegMovementSpeedMultiplier, 0.f, 1.f);
	}

	return 1.f;
}

float AProtoCharacter::GetBodyPartWeaponSpreadMultiplier() const
{
	const bool bLeftArmCrippled = IsBodyPartCrippled(EProtoBodyPart::LeftArm);
	const bool bRightArmCrippled = IsBodyPartCrippled(EProtoBodyPart::RightArm);
	if (bLeftArmCrippled && bRightArmCrippled)
	{
		return FMath::Max(1.f, BothCrippledArmsWeaponSpreadMultiplier);
	}

	if (bLeftArmCrippled || bRightArmCrippled)
	{
		return FMath::Max(1.f, OneCrippledArmWeaponSpreadMultiplier);
	}

	return 1.f;
}

float AProtoCharacter::GetBodyPartReloadTimeMultiplier() const
{
	const bool bLeftArmCrippled = IsBodyPartCrippled(EProtoBodyPart::LeftArm);
	const bool bRightArmCrippled = IsBodyPartCrippled(EProtoBodyPart::RightArm);
	if (bLeftArmCrippled && bRightArmCrippled)
	{
		return FMath::Max(1.f, BothCrippledArmsReloadTimeMultiplier);
	}

	if (bLeftArmCrippled || bRightArmCrippled)
	{
		return FMath::Max(1.f, OneCrippledArmReloadTimeMultiplier);
	}

	return 1.f;
}

float AProtoCharacter::GetBodyPartAttackRateMultiplier(EProtoWeaponItemType WeaponItemType) const
{
	const bool bLeftArmCrippled = IsBodyPartCrippled(EProtoBodyPart::LeftArm);
	const bool bRightArmCrippled = IsBodyPartCrippled(EProtoBodyPart::RightArm);
	if (!bLeftArmCrippled && !bRightArmCrippled)
	{
		return 1.f;
	}

	const bool bArmDrivenWeapon =
		WeaponItemType == EProtoWeaponItemType::Unarmed
		|| WeaponItemType == EProtoWeaponItemType::MeleeOneHanded
		|| WeaponItemType == EProtoWeaponItemType::MeleeTwoHanded
		|| WeaponItemType == EProtoWeaponItemType::Pistol
		|| WeaponItemType == EProtoWeaponItemType::Rifle
		|| WeaponItemType == EProtoWeaponItemType::Shotgun
		|| WeaponItemType == EProtoWeaponItemType::Explosive;
	if (!bArmDrivenWeapon)
	{
		return 1.f;
	}

	return bLeftArmCrippled && bRightArmCrippled
		? FMath::Clamp(BothCrippledArmsAttackRateMultiplier, 0.f, 1.f)
		: FMath::Clamp(OneCrippledArmAttackRateMultiplier, 0.f, 1.f);
}

float AProtoCharacter::GetBodyPartOutgoingDamageMultiplier(EProtoWeaponItemType WeaponItemType) const
{
	float DamageMultiplier = IsBodyPartCrippled(EProtoBodyPart::Torso)
		? FMath::Clamp(CrippledTorsoOutgoingDamageMultiplier, 0.f, 1.f)
		: 1.f;

	const bool bMeleeWeapon =
		WeaponItemType == EProtoWeaponItemType::Unarmed
		|| WeaponItemType == EProtoWeaponItemType::MeleeOneHanded
		|| WeaponItemType == EProtoWeaponItemType::MeleeTwoHanded;
	if (bMeleeWeapon && HasCrippledArm())
	{
		DamageMultiplier *= FMath::Clamp(CrippledArmMeleeDamageMultiplier, 0.f, 1.f);
	}

	return FMath::Clamp(DamageMultiplier, 0.f, 1.f);
}

float AProtoCharacter::GetBodyPartCriticalChanceMultiplier() const
{
	return IsBodyPartCrippled(EProtoBodyPart::Head)
		? FMath::Clamp(CrippledHeadCriticalChanceMultiplier, 0.f, 1.f)
		: 1.f;
}

EProtoBodyPart AProtoCharacter::ResolveBodyPartFromBone(FName BoneName) const
{
	const FString BoneString = BoneName.ToString().ToLower();
	if (BoneString.IsEmpty())
	{
		return EProtoBodyPart::Torso;
	}

	if (BoneString.Contains(TEXT("head")) || BoneString.Contains(TEXT("neck")))
	{
		return EProtoBodyPart::Head;
	}

	if (BoneString.Contains(TEXT("hand_l")) || BoneString.Contains(TEXT("lowerarm_l")) || BoneString.Contains(TEXT("upperarm_l")) || BoneString.Contains(TEXT("clavicle_l")) || (BoneString.Contains(TEXT("_l")) && BoneString.Contains(TEXT("arm"))))
	{
		return EProtoBodyPart::LeftArm;
	}

	if (BoneString.Contains(TEXT("hand_r")) || BoneString.Contains(TEXT("lowerarm_r")) || BoneString.Contains(TEXT("upperarm_r")) || BoneString.Contains(TEXT("clavicle_r")) || (BoneString.Contains(TEXT("_r")) && BoneString.Contains(TEXT("arm"))))
	{
		return EProtoBodyPart::RightArm;
	}

	if (BoneString.Contains(TEXT("foot_l")) || BoneString.Contains(TEXT("calf_l")) || BoneString.Contains(TEXT("thigh_l")) || (BoneString.Contains(TEXT("_l")) && BoneString.Contains(TEXT("leg"))))
	{
		return EProtoBodyPart::LeftLeg;
	}

	if (BoneString.Contains(TEXT("foot_r")) || BoneString.Contains(TEXT("calf_r")) || BoneString.Contains(TEXT("thigh_r")) || (BoneString.Contains(TEXT("_r")) && BoneString.Contains(TEXT("leg"))))
	{
		return EProtoBodyPart::RightLeg;
	}

	return EProtoBodyPart::Torso;
}

FText AProtoCharacter::GetBodyPartDisplayName(EProtoBodyPart BodyPart)
{
	switch (BodyPart)
	{
	case EProtoBodyPart::Head:
		return NSLOCTEXT("ProtoCharacter", "BodyPartHead", "Head");
	case EProtoBodyPart::Torso:
		return NSLOCTEXT("ProtoCharacter", "BodyPartTorso", "Torso");
	case EProtoBodyPart::LeftArm:
		return NSLOCTEXT("ProtoCharacter", "BodyPartLeftArm", "Left Arm");
	case EProtoBodyPart::RightArm:
		return NSLOCTEXT("ProtoCharacter", "BodyPartRightArm", "Right Arm");
	case EProtoBodyPart::LeftLeg:
		return NSLOCTEXT("ProtoCharacter", "BodyPartLeftLeg", "Left Leg");
	case EProtoBodyPart::RightLeg:
		return NSLOCTEXT("ProtoCharacter", "BodyPartRightLeg", "Right Leg");
	case EProtoBodyPart::None:
	default:
		return NSLOCTEXT("ProtoCharacter", "BodyPartNone", "None");
	}
}

void AProtoCharacter::ApplySavedDeathState()
{
	bIsDead = true;

	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->CancelAllAbilities();
		AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), 0.f);
	}

	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->StopMovementImmediately();
		MovementComponent->DisableMovement();
	}

	if (Controller)
	{
		Controller->StopMovement();
	}

	const UProtoEnemyData* EnemyData = GetCombatEnemyData();
	if (!IsValid(EnemyData) || EnemyData->bCanRagdoll)
	{
		ApplyDeathRagdollImpulse(0.f);
	}
	else
	{
		ApplyNonRagdollDeathPose();
	}

	ScheduleCorpseCleanup(EnemyData);
}

FProtoSavedCharacterActorState AProtoCharacter::MakeCharacterActorSaveData(FName WorldStateId) const
{
	FProtoSavedCharacterActorState SaveData;
	SaveData.WorldStateId = WorldStateId.IsNone() ? GetFName() : WorldStateId;
	SaveData.Transform = GetActorTransform();
	SaveData.bDead = bIsDead;
	if (IsValid(AttributeSet))
	{
		SaveData.Health = AttributeSet->GetHealth();
		SaveData.MaxHealth = AttributeSet->GetMaxHealth();
	}

	if (IsValid(InventoryComponent))
	{
		SaveData.InventoryState = InventoryComponent->MakeSaveData();
	}

	if (IsValid(EquipmentComponent))
	{
		SaveData.EquipmentState = EquipmentComponent->MakeSaveData();
	}

	SaveData.BodyParts = MakeBodyPartSaveData();

	return SaveData;
}

void AProtoCharacter::ApplyCharacterActorSaveData(const FProtoSavedCharacterActorState& SaveData)
{
	SetActorTransform(SaveData.Transform, false, nullptr, ETeleportType::TeleportPhysics);

	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetMaxHealthAttribute(), FMath::Max(0.f, SaveData.MaxHealth));
		AbilitySystemComponent->SetNumericAttributeBase(UProtoAttributeSet::GetHealthAttribute(), FMath::Clamp(SaveData.Health, 0.f, FMath::Max(0.f, SaveData.MaxHealth)));
	}

	if (IsValid(InventoryComponent))
	{
		InventoryComponent->ApplySaveData(SaveData.InventoryState);
	}

	if (IsValid(EquipmentComponent))
	{
		EquipmentComponent->ApplySaveData(SaveData.EquipmentState);
	}

	ApplyBodyPartSaveData(SaveData.BodyParts);

	if (SaveData.bDead)
	{
		ApplySavedDeathState();
	}
}

void AProtoCharacter::HandleEquippedWeaponChanged(UProtoWeaponData* NewWeaponData)
{
}

bool AProtoCharacter::IsWeaponReadyVisualActive() const
{
	return false;
}

void AProtoCharacter::HandleBackpackChanged(float Backpack, float BackpackMax)
{
}

UProtoEnemyData* AProtoCharacter::GetCombatEnemyData() const
{
	return nullptr;
}

void AProtoCharacter::ApplyDeadCollisionForContact()
{
	if (UCapsuleComponent* CharacterCapsule = GetCapsuleComponent())
	{
		CharacterCapsule->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		CharacterCapsule->SetCollisionResponseToAllChannels(ECR_Ignore);
		CharacterCapsule->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	}

	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	}
}

void AProtoCharacter::AwardKillExperience(AActor* DeathInstigator, const UProtoEnemyData* EnemyData) const
{
	if (!IsValid(EnemyData) || !EnemyData->bAwardExperienceOnDeath || EnemyData->ExperienceReward <= 0)
	{
		return;
	}

	AProtoCharacter* KillingCharacter = Cast<AProtoCharacter>(DeathInstigator);
	if (!IsValid(KillingCharacter))
	{
		return;
	}

	AProtoPlayerState* ProtoPlayerState = KillingCharacter->GetPlayerState<AProtoPlayerState>();
	if (!IsValid(ProtoPlayerState))
	{
		return;
	}

	UProtoProgressionComponent* ProgressionComponent = ProtoPlayerState->GetProgressionComponent();
	if (!IsValid(ProgressionComponent))
	{
		return;
	}

	const int32 PreviousPlayerLevel = ProgressionComponent->GetPlayerLevel();
	const int32 PreviousExperience = ProgressionComponent->GetCurrentExperience();
	const int32 PreviousExperienceRequiredForCurrentLevel = ProgressionComponent->GetExperienceRequiredForCurrentLevel();
	const int32 PreviousExperienceRequiredForNextLevel = ProgressionComponent->GetExperienceToNextLevel();
	const int32 ModifiedExperienceReward = ProgressionComponent->CalculateExperienceGain(EnemyData->ExperienceReward);

	ProgressionComponent->AddExperience(EnemyData->ExperienceReward);

	if (AProtoPlayerController* ProtoPlayerController = KillingCharacter->GetProtoPlayerController())
	{
		ProtoPlayerController->ShowExperiencePopup(
			ModifiedExperienceReward,
			PreviousPlayerLevel,
			PreviousExperience,
			PreviousExperienceRequiredForCurrentLevel,
			PreviousExperienceRequiredForNextLevel,
			ProgressionComponent->GetPlayerLevel(),
			ProgressionComponent->GetCurrentExperience(),
			ProgressionComponent->GetExperienceRequiredForCurrentLevel(),
			ProgressionComponent->GetExperienceToNextLevel());
	}

	UE_LOG(LogTemp, Log, TEXT("%s awarded %d kill XP for %s."),
		*GetNameSafe(KillingCharacter),
		ModifiedExperienceReward,
		*GetNameSafe(EnemyData));
}

void AProtoCharacter::AddDeathCurrencyLoot(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData) || !EnemyData->bCanBeLooted || !EnemyData->bDropsCurrency || !EnemyData->bAwardCurrencyOnDeath || EnemyData->CurrencyReward <= 0)
	{
		return;
	}

	UProtoInventoryComponent* LootInventoryComponent = GetInventoryComponent();
	if (!IsValid(LootInventoryComponent) || !LootInventoryComponent->AddCurrency(EnemyData->CurrencyReward))
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("%s added %d death currency loot from %s."),
		*GetNameSafe(this),
		EnemyData->CurrencyReward,
		*GetNameSafe(EnemyData));
}

void AProtoCharacter::ApplyEnemyCorpseLootRules(const UProtoEnemyData* EnemyData)
{
	UProtoInventoryComponent* CorpseInventory = GetInventoryComponent();
	if (!IsValid(CorpseInventory))
	{
		return;
	}

	if (IsValid(EnemyData) && (!EnemyData->bCanBeLooted || !EnemyData->bDropsCurrency))
	{
		CorpseInventory->ClearCurrency();
	}

	if (IsValid(EnemyData) && (!EnemyData->bCanBeLooted || !EnemyData->bDropsInventory))
	{
		CorpseInventory->ClearItems();
	}

	if (!IsValid(EnemyData) || (EnemyData->bCanBeLooted && (EnemyData->bDropsEquippedWeapon || EnemyData->bDropsEquippedArmor)))
	{
		AddEquippedItemsToCorpseLoot();
	}

	if (IsValid(EnemyData) && (!EnemyData->bCanBeLooted || !EnemyData->bDropsEquippedWeapon || !EnemyData->bDropsEquippedArmor))
	{
		RemoveEquippedItemsFromCorpseLoot();
	}
}

void AProtoCharacter::ReportKillChallengeCredit(AActor* DeathInstigator, const UProtoEnemyData* EnemyData, EProtoEnemyType FallbackEnemyType) const
{
	AProtoCharacter* KillingCharacter = Cast<AProtoCharacter>(DeathInstigator);
	if (!IsValid(KillingCharacter))
	{
		return;
	}

	AProtoPlayerState* ProtoPlayerState = KillingCharacter->GetPlayerState<AProtoPlayerState>();
	if (!IsValid(ProtoPlayerState))
	{
		return;
	}

	UProtoChallengeComponent* ChallengeComponent = ProtoPlayerState->GetChallengeComponent();
	if (!IsValid(ChallengeComponent))
	{
		return;
	}

	const EProtoEnemyType EnemyType = IsValid(EnemyData) ? EnemyData->EnemyType : FallbackEnemyType;
	const FName SpecificEnemyId = IsValid(EnemyData) ? EnemyData->EnemyId : NAME_None;
	ChallengeComponent->ReportKill(EnemyType, SpecificEnemyId, GetLastDamageWeaponData());
}

void AProtoCharacter::RecordPlayerEnemyEvent(AActor* EventInstigator, UProtoEventData* EventData) const
{
	if (!IsValid(EventData))
	{
		return;
	}

	AProtoCharacter* InstigatorCharacter = Cast<AProtoCharacter>(EventInstigator);
	AProtoPlayerState* ProtoPlayerState = IsValid(InstigatorCharacter)
		? InstigatorCharacter->GetPlayerState<AProtoPlayerState>()
		: nullptr;
	UProtoEventComponent* EventComponent = IsValid(ProtoPlayerState)
		? ProtoPlayerState->GetEventComponent()
		: nullptr;
	if (!IsValid(EventComponent))
	{
		return;
	}

	EventComponent->RecordEvent(EventData, InstigatorCharacter, const_cast<AProtoCharacter*>(this));
}

void AProtoCharacter::RecordPlayerEnemyDeathEvent(AActor* EventInstigator, const UProtoEnemyData* EnemyData) const
{
	if (!IsValid(EnemyData))
	{
		return;
	}

	AProtoCharacter* InstigatorCharacter = Cast<AProtoCharacter>(EventInstigator);
	if (!IsValid(InstigatorCharacter))
	{
		return;
	}

	if (EnemyData->bPlayerKillIsCrime)
	{
		const UProtoCrimeData* CrimeData = EnemyData->CrimeData;
		UProtoCrimeFunctionLibrary::ReportCrime(
			InstigatorCharacter,
			InstigatorCharacter,
			const_cast<AProtoCharacter*>(this),
			ResolveDeathEnemyCrimeOwnerTribe(EnemyData),
			ResolveDeathWitnessedMurderEvent(EnemyData),
			ResolveDeathUnwitnessedMurderEvent(EnemyData),
			IsValid(CrimeData) ? CrimeData->WitnessRadius : EnemyData->CrimeWitnessRadius,
			IsValid(CrimeData) ? CrimeData->bRequiresLineOfSight : EnemyData->bCrimeRequiresLineOfSight,
			IsValid(CrimeData) ? CrimeData->bAlertWitnesses : EnemyData->bAlertWitnessesOnCrime,
			IsValid(CrimeData) ? CrimeData->MurderWitnessReaction : EProtoCrimeWitnessReaction::Attack);
		return;
	}

	RecordPlayerEnemyEvent(EventInstigator, EnemyData->EventToRecordWhenKilledByPlayer.Get());
}

bool AProtoCharacter::CanEnemyCorpseBeLooted(const UProtoEnemyData* EnemyData) const
{
	return !IsValid(EnemyData) || EnemyData->bCanBeLooted;
}

FText AProtoCharacter::GetEnemyCorpseContactActionText(const UProtoEnemyData* EnemyData) const
{
	if (IsValid(EnemyData) && !EnemyData->DeathContactActionText.IsEmpty())
	{
		return EnemyData->DeathContactActionText;
	}

	return NSLOCTEXT("ProtoCharacter", "DefaultCorpseLootAction", "E) Loot");
}

void AProtoCharacter::GiveAbilities()
{
	if (!IsValid(AbilitySystemComponent)) return;
	
	for (const auto& Ability : Abilities)
	{
		FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Ability, 1);
		
		AbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}

void AProtoCharacter::BindDeathDelegates()
{
	if (!IsValid(AbilitySystemComponent) || HealthChangedHandle.IsValid())
	{
		return;
	}

	HealthChangedHandle = AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute())
		.AddUObject(this, &ThisClass::HandleHealthChanged);
}

void AProtoCharacter::UnbindDeathDelegates()
{
	if (IsValid(AbilitySystemComponent) && HealthChangedHandle.IsValid())
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute()).Remove(HealthChangedHandle);
	}

	HealthChangedHandle.Reset();
}

void AProtoCharacter::HandleHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	if (!bIsDead && ChangeData.NewValue <= 0.f)
	{
		Die(LastDamageSource.Get());
	}
}

void AProtoCharacter::InitializeBodyPartConditions()
{
	MaxBodyPartCondition = FMath::Max(1.f, MaxBodyPartCondition);

	static constexpr EProtoBodyPart BodyParts[] =
	{
		EProtoBodyPart::Head,
		EProtoBodyPart::Torso,
		EProtoBodyPart::LeftArm,
		EProtoBodyPart::RightArm,
		EProtoBodyPart::LeftLeg,
		EProtoBodyPart::RightLeg
	};

	for (const EProtoBodyPart BodyPart : BodyParts)
	{
		float& Condition = BodyPartConditions.FindOrAdd(BodyPart);
		if (Condition <= 0.f && !CrippledBodyParts.Contains(BodyPart))
		{
			Condition = MaxBodyPartCondition;
		}
	}
}

TArray<FProtoSavedBodyPartState> AProtoCharacter::MakeBodyPartSaveData() const
{
	TArray<FProtoSavedBodyPartState> SavedBodyParts;
	SavedBodyParts.Reserve(BodyPartConditions.Num());

	for (const TPair<EProtoBodyPart, float>& BodyPartCondition : BodyPartConditions)
	{
		if (BodyPartCondition.Key == EProtoBodyPart::None)
		{
			continue;
		}

		FProtoSavedBodyPartState SavedBodyPart;
		SavedBodyPart.BodyPart = BodyPartCondition.Key;
		SavedBodyPart.Condition = FMath::Clamp(BodyPartCondition.Value, 0.f, MaxBodyPartCondition);
		SavedBodyPart.bCrippled = CrippledBodyParts.Contains(BodyPartCondition.Key);
		SavedBodyParts.Add(SavedBodyPart);
	}

	return SavedBodyParts;
}

void AProtoCharacter::ApplyBodyPartSaveData(const TArray<FProtoSavedBodyPartState>& SavedBodyParts)
{
	BodyPartConditions.Reset();
	CrippledBodyParts.Reset();

	for (const FProtoSavedBodyPartState& SavedBodyPart : SavedBodyParts)
	{
		if (SavedBodyPart.BodyPart == EProtoBodyPart::None)
		{
			continue;
		}

		BodyPartConditions.Add(SavedBodyPart.BodyPart, FMath::Clamp(SavedBodyPart.Condition, 0.f, MaxBodyPartCondition));
		if (SavedBodyPart.bCrippled || SavedBodyPart.Condition <= 0.f)
		{
			CrippledBodyParts.Add(SavedBodyPart.BodyPart);
		}
	}

	InitializeBodyPartConditions();

	for (const TPair<EProtoBodyPart, float>& BodyPartCondition : BodyPartConditions)
	{
		if (BodyPartCondition.Key != EProtoBodyPart::None)
		{
			OnBodyPartConditionChanged.Broadcast(this, BodyPartCondition.Key, BodyPartCondition.Value);
		}
	}
}

void AProtoCharacter::ApplyDeathRagdollImpulse(float ImpulseMultiplier)
{
	USkeletalMeshComponent* CharacterMesh = GetMesh();
	if (!IsValid(CharacterMesh))
	{
		return;
	}

	ApplyDeadCollisionForContact();

	CharacterMesh->SetCollisionProfileName(TEXT("Ragdoll"));
	CharacterMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CharacterMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	CharacterMesh->SetSimulatePhysics(true);
	CharacterMesh->WakeAllRigidBodies();

	const float FinalImpulseStrength = LastDamageImpulseStrength * FMath::Max(0.f, ImpulseMultiplier);
	if (FinalImpulseStrength <= 0.f)
	{
		return;
	}

	const FVector ImpulseDirection = LastDamageImpulseDirection.IsNearlyZero()
		? -GetActorForwardVector()
		: LastDamageImpulseDirection.GetSafeNormal();
	const FVector ImpactPoint = bHasLastDamageImpact
		? LastDamageImpactPoint
		: CharacterMesh->GetComponentLocation();

	CharacterMesh->AddImpulseAtLocation(
		ImpulseDirection * FinalImpulseStrength,
		ImpactPoint,
		LastDamageHitBoneName);
}

void AProtoCharacter::ApplyNonRagdollDeathPose()
{
	ApplyDeadCollisionForContact();

	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		CharacterMesh->SetSimulatePhysics(false);
		CharacterMesh->bPauseAnims = true;
	}
}

void AProtoCharacter::ScheduleCorpseCleanup(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData) || EnemyData->bPersistCorpse || EnemyData->CorpseLifetime <= 0.f)
	{
		return;
	}

	SetLifeSpan(EnemyData->CorpseLifetime);
}

void AProtoCharacter::AddEquippedItemsToCorpseLoot()
{
	UProtoInventoryComponent* CorpseInventory = GetInventoryComponent();
	UProtoEquipmentComponent* CorpseEquipment = GetEquipmentComponent();
	if (!IsValid(CorpseInventory) || !IsValid(CorpseEquipment))
	{
		return;
	}

	if (UProtoWeaponData* EquippedWeaponData = CorpseEquipment->GetEquippedWeaponData())
	{
		FProtoInventoryEntry ExistingEntry;
		if (EquippedWeaponData->bCanDrop && !CorpseInventory->GetInventoryEntry(EquippedWeaponData, ExistingEntry))
		{
			CorpseInventory->AddItemWithInstanceData(
				EquippedWeaponData,
				1,
				CorpseEquipment->GetEquippedWeaponClipAmmo(),
				CorpseEquipment->GetEquippedWeaponCondition());
		}
	}

	if (UProtoArmorData* FullBodyArmorData = CorpseEquipment->GetEquippedFullBodyArmorData())
	{
		FProtoInventoryEntry ExistingEntry;
		if (FullBodyArmorData->bCanDrop && !CorpseInventory->GetInventoryEntry(FullBodyArmorData, ExistingEntry))
		{
			CorpseInventory->AddItemWithInstanceData(
				FullBodyArmorData,
				1,
				INDEX_NONE,
				CorpseEquipment->GetEquippedFullBodyArmorCondition());
		}
		return;
	}

	if (UProtoArmorData* BodyArmorData = CorpseEquipment->GetEquippedBodyArmorData())
	{
		FProtoInventoryEntry ExistingEntry;
		if (BodyArmorData->bCanDrop && !CorpseInventory->GetInventoryEntry(BodyArmorData, ExistingEntry))
		{
			CorpseInventory->AddItemWithInstanceData(
				BodyArmorData,
				1,
				INDEX_NONE,
				CorpseEquipment->GetEquippedBodyArmorCondition());
		}
	}

	if (UProtoArmorData* HeadwearData = CorpseEquipment->GetEquippedHeadwearData())
	{
		FProtoInventoryEntry ExistingEntry;
		if (HeadwearData->bCanDrop && !CorpseInventory->GetInventoryEntry(HeadwearData, ExistingEntry))
		{
			CorpseInventory->AddItemWithInstanceData(
				HeadwearData,
				1,
				INDEX_NONE,
				CorpseEquipment->GetEquippedHeadwearCondition());
		}
	}
}

void AProtoCharacter::RemoveEquippedItemsFromCorpseLoot()
{
	const UProtoEnemyData* EnemyData = GetCombatEnemyData();
	UProtoInventoryComponent* CorpseInventory = GetInventoryComponent();
	UProtoEquipmentComponent* CorpseEquipment = GetEquipmentComponent();
	if (!IsValid(CorpseInventory) || !IsValid(CorpseEquipment) || !IsValid(EnemyData))
	{
		return;
	}

	if (!EnemyData->bDropsEquippedWeapon)
	{
		CorpseInventory->RemoveItem(CorpseEquipment->GetEquippedWeaponData(), 1);
	}

	if (!EnemyData->bDropsEquippedArmor)
	{
		CorpseInventory->RemoveItem(CorpseEquipment->GetEquippedFullBodyArmorData(), 1);
		CorpseInventory->RemoveItem(CorpseEquipment->GetEquippedBodyArmorData(), 1);
		CorpseInventory->RemoveItem(CorpseEquipment->GetEquippedHeadwearData(), 1);
	}
}











