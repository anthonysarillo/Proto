// Sarillo Creative Co.


#include "ProtoCharacter.h"

#include "Components/ProtoBehaviorComponent.h"
#include "Components/ProtoEquipmentComponent.h"
#include "Components/ProtoInventoryComponent.h"
#include "Components/CapsuleComponent.h"
#include "Data/World/ProtoEnemyData.h"
#include "Data/Events/ProtoEventData.h"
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

	OnDied.Broadcast(this);

	UE_LOG(LogTemp, Log, TEXT("%s died. Instigator=%s."), *GetNameSafe(this), *GetNameSafe(DeathInstigator));
}

void AProtoCharacter::RecordLastDamageSource(AActor* DamageSource, UProtoWeaponData* DamageWeaponData)
{
	LastDamageSource = DamageSource;
	LastDamageWeaponData = DamageWeaponData;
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

	ProgressionComponent->AddExperience(EnemyData->ExperienceReward);

	if (AProtoPlayerController* ProtoPlayerController = KillingCharacter->GetProtoPlayerController())
	{
		ProtoPlayerController->ShowExperiencePopup(
			EnemyData->ExperienceReward,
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
		EnemyData->ExperienceReward,
		*GetNameSafe(EnemyData));
}

void AProtoCharacter::AddDeathCurrencyLoot(const UProtoEnemyData* EnemyData)
{
	if (!IsValid(EnemyData) || !EnemyData->bAwardCurrencyOnDeath || EnemyData->CurrencyReward <= 0)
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
		UProtoEventData* WitnessedEvent = IsValid(EnemyData->WitnessedMurderEvent.Get())
			? EnemyData->WitnessedMurderEvent.Get()
			: EnemyData->EventToRecordWhenKilledByPlayer.Get();
		UProtoCrimeFunctionLibrary::ReportCrime(
			InstigatorCharacter,
			InstigatorCharacter,
			const_cast<AProtoCharacter*>(this),
			EnemyData->TribeTag,
			WitnessedEvent,
			EnemyData->UnwitnessedMurderEvent.Get(),
			EnemyData->CrimeWitnessRadius,
			EnemyData->bCrimeRequiresLineOfSight,
			EnemyData->bAlertWitnessesOnCrime);
		return;
	}

	RecordPlayerEnemyEvent(EventInstigator, EnemyData->EventToRecordWhenKilledByPlayer.Get());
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











