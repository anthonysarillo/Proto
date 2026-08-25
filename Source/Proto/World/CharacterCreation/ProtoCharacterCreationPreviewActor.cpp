// Sarillo Creative Co.

#include "World/CharacterCreation/ProtoCharacterCreationPreviewActor.h"

#include "Characters/Player/Components/ProtoAppearanceComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkeletalMeshComponent.h"

AProtoCharacterCreationPreviewActor::AProtoCharacterCreationPreviewActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>("SceneRoot");
	SetRootComponent(SceneRoot);

	PreviewMesh = CreateDefaultSubobject<USkeletalMeshComponent>("PreviewMesh");
	PreviewMesh->SetupAttachment(SceneRoot);
	PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	AppearanceComponent = CreateDefaultSubobject<UProtoAppearanceComponent>("AppearanceComponent");
	Tags.AddUnique(TEXT("CharacterCreationPreview"));
}

void AProtoCharacterCreationPreviewActor::ApplyPreviewAppearance(EProtoCharacterSex Sex, EProtoCharacterRace Race)
{
	if (IsValid(AppearanceComponent))
	{
		AppearanceComponent->SetAppearance(Sex, Race);
	}
}
