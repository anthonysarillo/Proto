// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "ProtoAnimNotify_AttachWeaponVisual.generated.h"

UENUM(BlueprintType)
enum class EProtoWeaponVisualAttachState : uint8
{
	Holstered,
	Ready
};

UCLASS(DisplayName="Proto Attach Weapon Visual")
class PROTO_API UProtoAnimNotify_AttachWeaponVisual : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Weapon Visual", meta=(AllowPrivateAccess="true"))
	EProtoWeaponVisualAttachState AttachState = EProtoWeaponVisualAttachState::Ready;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Weapon Visual|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogNotify = true;
};
