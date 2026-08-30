// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoContainer.generated.h"

class UBoxComponent;
class UProtoAccessComponent;
class UProtoAccessData;
class UProtoContactableComponent;
class UProtoInventoryComponent;
class UProtoLootTableData;
class UProtoVendorData;
class UProtoVendorComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoContainer : public AActor
{
	GENERATED_BODY()

public:
	AProtoContainer();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Container")
	void RefreshContactState();

	UFUNCTION(BlueprintPure, Category="Proto|Container|Components")
	UProtoInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Container|Components")
	UProtoContactableComponent* GetContactableComponent() const { return ContactableComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Container|Components")
	UProtoVendorComponent* GetVendorComponent() const { return VendorComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Container|Components")
	UProtoAccessComponent* GetAccessComponent() const { return AccessComponent; }

	UFUNCTION(BlueprintPure, Category="Proto|Container|Save")
	FName GetWorldStateId() const;

	UFUNCTION(BlueprintPure, Category="Proto|Container|Save")
	FName GetConfiguredWorldStateId() const { return WorldStateId; }

	UFUNCTION(BlueprintCallable, Category="Proto|Container|Save")
	FProtoSavedContainerActorState MakeContainerSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Container|Save")
	void ApplyContainerSaveData(const FProtoSavedContainerActorState& SaveData);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UStaticMeshComponent> ContainerMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UBoxComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UProtoInventoryComponent> InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UProtoVendorComponent> VendorComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Container|Components")
	TObjectPtr<UProtoAccessComponent> AccessComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Contact")
	FText DisplayName = NSLOCTEXT("ProtoContainer", "DefaultContainerName", "Container");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Contact")
	FText OpenActionText = NSLOCTEXT("ProtoContainer", "DefaultOpenActionText", "E) Open");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Vendor")
	TObjectPtr<UProtoVendorData> VendorData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Access")
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Loot")
	TArray<TObjectPtr<UProtoLootTableData>> LootTables;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Container|Save")
	FName WorldStateId = NAME_None;

private:
	UPROPERTY(Transient)
	bool bLootTablesApplied = false;

	UFUNCTION()
	void HandleInventoryChanged();

	UFUNCTION()
	void HandleCurrencyChanged(int32 NewCurrency);

	void ApplyLootTables();
};
