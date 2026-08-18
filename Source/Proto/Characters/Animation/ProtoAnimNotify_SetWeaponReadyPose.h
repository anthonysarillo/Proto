// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "ProtoAnimNotify_SetWeaponReadyPose.generated.h"

UENUM(BlueprintType)
enum class EProtoWeaponReadyPoseState : uint8
{
	Holstered,
	Ready
};

UCLASS(DisplayName="Proto Set Weapon Ready Pose")
class PROTO_API UProtoAnimNotify_SetWeaponReadyPose : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Weapon Ready Pose", meta=(AllowPrivateAccess="true"))
	EProtoWeaponReadyPoseState PoseState = EProtoWeaponReadyPoseState::Ready;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Weapon Ready Pose|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogNotify = true;
};
