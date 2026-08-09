// Sarillo Creative Co.


#include "ProtoCharacter.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/ProtoAbilitySystemComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"


AProtoCharacter::AProtoCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	GetCapsuleComponent()->InitCapsuleSize(40.f, 90.f);
	
	GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -90.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	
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
		
		BindDeathDelegate();
		CheckDeathFromHealth(AttributeSet->GetHealth());
	}
}

void AProtoCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	GiveAbilities();
}

void AProtoCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	UnbindDeathDelegate();
	
	Super::EndPlay(EndPlayReason);
}

UAbilitySystemComponent* AProtoCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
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

void AProtoCharacter::RecordLastDamageSource(AActor* DamageSourceActor)
{
	LastDamageSourceActor = DamageSourceActor;
	HandleDamageSourceRecorded(DamageSourceActor);
}

void AProtoCharacter::HandleDamageSourceRecorded(AActor* DamageSourceActor)
{
}

void AProtoCharacter::Die()
{
	if (bIsDead)
	{
		return;
	}

	bIsDead = true;

	if (IsValid(AbilitySystemComponent))
	{
		AbilitySystemComponent->CancelAllAbilities();
	}

	HandleDeath();
	
	UE_LOG(LogTemp, Log, TEXT("%s died."), *GetName());
}

void AProtoCharacter::HandleDeath()
{
	if (UCharacterMovementComponent* MovementComponent = GetCharacterMovement())
	{
		MovementComponent->StopMovementImmediately();
		MovementComponent->DisableMovement();
	}

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AProtoCharacter::BindDeathDelegate()
{
	if (!IsValid(AbilitySystemComponent)) return;
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute()).AddUObject(this, &ThisClass::HandleHealthChanged);
}

void AProtoCharacter::UnbindDeathDelegate()
{
	if (!IsValid(AbilitySystemComponent)) return;
	

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(UProtoAttributeSet::GetHealthAttribute()).RemoveAll(this);
}

void AProtoCharacter::HandleHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	CheckDeathFromHealth(ChangeData.NewValue);
}

void AProtoCharacter::CheckDeathFromHealth(float Health)
{
	if (Health <= 0.f)
	{
		Die();
	}
}





