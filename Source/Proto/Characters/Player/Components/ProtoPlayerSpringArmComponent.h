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

	UFUNCTION(BlueprintCallable, Category="Proto|SpringArm")
	void SetDesiredTargetArmLength(float NewTargetArmLength, bool bSnap = false);

protected:
	
private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|SpringArm|Camera", meta=(AllowPrivateAccess="true"))
	bool bSmoothTargetArmLength = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|SpringArm|Camera", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float TargetArmLengthInterpSpeed = 12.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|SpringArm|Camera", meta=(AllowPrivateAccess="true"))
	float DesiredTargetArmLength = 0.f;

	// SpringArm relative location in the Standing state
	FVector StandingRelativeLocation;
	
	float StandingCapsuleHalfHeight;
	bool bCachedStandingData = false;
	
};
