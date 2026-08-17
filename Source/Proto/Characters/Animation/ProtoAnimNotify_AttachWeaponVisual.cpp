// Sarillo Creative Co.

#include "Characters/Animation/ProtoAnimNotify_AttachWeaponVisual.h"

#include "Characters/Components/ProtoEquipmentComponent.h"
#include "Characters/ProtoCharacter.h"
#include "Components/SkeletalMeshComponent.h"

FString UProtoAnimNotify_AttachWeaponVisual::GetNotifyName_Implementation() const
{
	return AttachState == EProtoWeaponVisualAttachState::Ready
		? TEXT("Attach Weapon: Ready")
		: TEXT("Attach Weapon: Holstered");
}

void UProtoAnimNotify_AttachWeaponVisual::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!IsValid(MeshComp))
	{
		return;
	}

	AProtoCharacter* ProtoCharacter = Cast<AProtoCharacter>(MeshComp->GetOwner());
	if (!IsValid(ProtoCharacter))
	{
		return;
	}

	UProtoEquipmentComponent* EquipmentComponent = ProtoCharacter->GetEquipmentComponent();
	if (!IsValid(EquipmentComponent))
	{
		return;
	}

	if (bLogNotify)
	{
		UE_LOG(LogTemp, Log, TEXT("Weapon attach notify fired: Character=%s Animation=%s AttachState=%s."),
			*GetNameSafe(ProtoCharacter),
			*GetNameSafe(Animation),
			AttachState == EProtoWeaponVisualAttachState::Ready ? TEXT("Ready") : TEXT("Holstered"));
	}

	EquipmentComponent->SetWeaponReadyVisual(AttachState == EProtoWeaponVisualAttachState::Ready);
}
