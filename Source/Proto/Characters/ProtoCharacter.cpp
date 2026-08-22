// Sarillo Creative Co.


#include "ProtoCharacter.h"

#include "Components/ProtoEquipmentComponent.h"
#include "Components/ProtoInventoryComponent.h"
#include "Components/CapsuleComponent.h"
#include "GAS/ProtoAbilitySystemComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/Core/ProtoPlayerController.h"


AProtoCharacter::AProtoCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCapsuleComponent()->InitCapsuleSize(40.f, 90.f);
	
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));

	EquipmentComponent = CreateDefaultSubobject<UProtoEquipmentComponent>("EquipmentComponent");
	InventoryComponent = CreateDefaultSubobject<UProtoInventoryComponent>("InventoryComponent");
	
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

void AProtoCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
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











