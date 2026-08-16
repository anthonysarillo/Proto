// Sarillo Creative Co.


#include "ProtoCharacter.h"

#include "Components/ProtoEquipmentComponent.h"
#include "Components/ProtoInventoryComponent.h"
#include "Components/CapsuleComponent.h"
#include "GAS/ProtoAbilitySystemComponent.h"
#include "GAS/Attributes/ProtoAttributeSet.h"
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
}

void AProtoCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	GiveAbilities();
}

void AProtoCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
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











