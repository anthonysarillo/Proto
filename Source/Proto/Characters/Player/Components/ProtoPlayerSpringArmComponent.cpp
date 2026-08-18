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
	
	DesiredTargetArmLength = TargetArmLength;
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

void UProtoPlayerSpringArmComponent::SetDesiredTargetArmLength(float NewTargetArmLength, bool bSnap)
{
	DesiredTargetArmLength = FMath::Max(0.f, NewTargetArmLength);

	if (bSnap || !bSmoothTargetArmLength || TargetArmLengthInterpSpeed <= 0.f)
	{
		TargetArmLength = DesiredTargetArmLength;
	}
}


void UProtoPlayerSpringArmComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bSmoothTargetArmLength && TargetArmLengthInterpSpeed > 0.f)
	{
		TargetArmLength = FMath::FInterpTo(TargetArmLength, DesiredTargetArmLength, DeltaTime, TargetArmLengthInterpSpeed);
	}
	else
	{
		TargetArmLength = DesiredTargetArmLength;
	}
	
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

