// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoReadableActor.generated.h"

class UBoxComponent;
class UProtoCollectibleData;
class UProtoContactableComponent;
class UProtoContactableData;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoReadableActor : public AActor
{
	GENERATED_BODY()

public:
	AProtoReadableActor();

	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintPure, Category="Proto|Readable|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Readable")
	UProtoCollectibleData* GetReadableData() const { return ReadableData; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Readable|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Readable|Components")
	TObjectPtr<UStaticMeshComponent> ReadableMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Readable|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Readable|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Readable|Data")
	TObjectPtr<UProtoCollectibleData> ReadableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Readable|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Readable|Contact")
	FText DisplayName = NSLOCTEXT("ProtoReadableActor", "DefaultReadableName", "Readable");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Readable|Contact")
	FText ReadActionText = NSLOCTEXT("ProtoReadableActor", "DefaultReadAction", "E) Read");

private:
	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void RefreshContactState();
};
