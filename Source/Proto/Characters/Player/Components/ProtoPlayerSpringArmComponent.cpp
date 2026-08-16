// Sarillo Creative Co.


#include "ProtoPlayerSpringArmComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"


UProtoPlayerSpringArmComponent::UProtoPlayerSpringArmComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


void UProtoPlayerSpringArmComponent::BeginPlay()
{
	Super::BeginPlay();
	
	StandingRelativeLocation = GetRelativeLocation();
	
	if (ACharacter* OwningCharacter = Cast<ACharacter>(GetOwner()))
	{
		if (UCapsuleComponent* CapsuleComponent = OwningCharacter->GetCapsuleComponent())
		{
			StandingCapsuleHalfHeight = CapsuleComponent->GetUnscaledCapsuleHalfHeight();
			bCachedStandingData = StandingCapsuleHalfHeight > KINDA_SMALL_NUMBER;
		}
	}
}


void UProtoPlayerSpringArmComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!bCachedStandingData) return;
	
	ACharacter* OwningCharacter = Cast<ACharacter>(GetOwner());
	if (!OwningCharacter) return;
	
	UCapsuleComponent* CapsuleComponent = OwningCharacter->GetCapsuleComponent();
	if (!CapsuleComponent) return;
	
	const float CurrentHalfHeight = CapsuleComponent->GetUnscaledCapsuleHalfHeight();
	const float HalfHeightDifference = StandingCapsuleHalfHeight - CurrentHalfHeight;
	
	FVector TargetRelativeLocation = StandingRelativeLocation;
	
	if (HalfHeightDifference > KINDA_SMALL_NUMBER)
	{
		const float Scale = CapsuleComponent->GetShapeScale();
		const float ZOffset = HalfHeightDifference * Scale;
		
		TargetRelativeLocation.Z += ZOffset;
	}
	
	SetRelativeLocation(TargetRelativeLocation);
}

