// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SpringArmComponent.h"
#include "ProtoPlayerSpringArmComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoPlayerSpringArmComponent : public USpringArmComponent
{
	GENERATED_BODY()

public:
	UProtoPlayerSpringArmComponent();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	
private:
	// SpringArm relative location in the Standing state
	FVector StandingRelativeLocation;
	
	float StandingCapsuleHalfHeight;
	bool bCachedStandingData = false;
	
};
