// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoCharacterCreationStageActor.generated.h"

class UCameraComponent;
class UDirectionalLightComponent;
class USceneComponent;
class USkyLightComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoCharacterCreationStageActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoCharacterCreationStageActor();
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|CharacterCreation")
	void ActivateStageCamera();

	UFUNCTION(BlueprintPure, Category="Proto|CharacterCreation")
	UCameraComponent* GetStageCamera() const { return StageCamera; }

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UCameraComponent> StageCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UDirectionalLightComponent> KeyLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USkyLightComponent> SkyLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CharacterCreation", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMeshComponent> FloorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation|Camera", meta=(AllowPrivateAccess="true"))
	bool bActivateCameraOnBeginPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|CharacterCreation|Camera", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float CameraBlendTime = 0.f;
};
