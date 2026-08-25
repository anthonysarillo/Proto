// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Subsystems/ProtoCharacterCreationSubsystem.h"
#include "ProtoCharacterCreationPreviewActor.generated.h"

class UProtoAppearanceComponent;
class USceneComponent;
class USkeletalMeshComponent;

UCLASS()
class PROTO_API AProtoCharacterCreationPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoCharacterCreationPreviewActor();

	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	void ApplyPreviewAppearance(EProtoCharacterSex Sex, EProtoCharacterRace Race);

	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	UProtoAppearanceComponent* GetAppearanceComponent() const { return AppearanceComponent; }

	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	USkeletalMeshComponent* GetPreviewMesh() const { return PreviewMesh; }

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USkeletalMeshComponent> PreviewMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoAppearanceComponent> AppearanceComponent;
};
