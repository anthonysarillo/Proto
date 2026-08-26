// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "ProtoAnimNotify_RangedAttackHit.generated.h"

UCLASS(DisplayName="Proto Ranged Attack Hit")
class PROTO_API UProtoAnimNotify_RangedAttackHit : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

	virtual FString GetNotifyName_Implementation() const override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Ranged Hit|Damage", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Ranged Hit|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogHits = true;
};
