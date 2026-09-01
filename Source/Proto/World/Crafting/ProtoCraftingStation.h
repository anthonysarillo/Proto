// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProtoCraftingStation.generated.h"

class AProtoPlayer;
class UBoxComponent;
class UProtoContactableComponent;
class UProtoContactableData;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoCraftingStation : public AActor
{
	GENERATED_BODY()

public:
	AProtoCraftingStation();

	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|Crafting")
	void K2_OnCraftingStationContacted(AProtoPlayer* Player);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Components")
	TObjectPtr<UStaticMeshComponent> StationMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Contact")
	TObjectPtr<UProtoContactableData> ContactableData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Contact")
	FText DisplayName = NSLOCTEXT("ProtoCraftingStation", "DefaultStationName", "The Kitchen Sink");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Contact")
	FText OpenActionText = NSLOCTEXT("ProtoCraftingStation", "DefaultOpenAction", "E) Open");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Crafting|Contact")
	FText PromptDetailText;

private:
	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);

	void RefreshContactInfo();
};
