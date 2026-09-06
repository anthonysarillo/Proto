// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoCraftingComponent.generated.h"

class UProtoCraftingSpecData;
class UProtoHumanComponent;
class UProtoInventoryComponent;
class UProtoTalentComponent;

USTRUCT(BlueprintType)
struct FProtoSavedCraftingState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Save|Crafting")
	TArray<TSoftObjectPtr<UProtoCraftingSpecData>> UnlockedSpecs;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoCraftingSpecsChanged);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoCraftingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoCraftingComponent();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting")
	void InitializeCraftingDependencies(UProtoHumanComponent* NewHumanComponent, UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	TArray<UProtoCraftingSpecData*> GetUnlockedSpecs() const;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	bool IsSpecUnlocked(UProtoCraftingSpecData* SpecData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	bool CanUnlockSpec(UProtoCraftingSpecData* SpecData, FText& OutFailureReason) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting")
	bool UnlockSpec(UProtoCraftingSpecData* SpecData);

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	bool CanCraftSpec(UProtoCraftingSpecData* SpecData, const UProtoInventoryComponent* InventoryComponent, FText& OutFailureReason) const;

	UFUNCTION(BlueprintPure, Category="Proto|Crafting")
	int32 GetMaxCraftQuantity(UProtoCraftingSpecData* SpecData, const UProtoInventoryComponent* InventoryComponent) const;

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting")
	bool CraftSpec(UProtoCraftingSpecData* SpecData, UProtoInventoryComponent* InventoryComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting")
	bool CraftSpecQuantity(UProtoCraftingSpecData* SpecData, UProtoInventoryComponent* InventoryComponent, int32 Quantity);

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting|Save")
	FProtoSavedCraftingState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Crafting|Save")
	void ApplySaveData(const FProtoSavedCraftingState& SaveData);

	UPROPERTY(BlueprintAssignable, Category="Proto|Crafting")
	FOnProtoCraftingSpecsChanged OnCraftingSpecsChanged;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Crafting", meta=(AllowPrivateAccess="true"))
	TArray<TObjectPtr<UProtoCraftingSpecData>> StartingUnlockedSpecs;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Crafting", meta=(AllowPrivateAccess="true"))
	TArray<TObjectPtr<UProtoCraftingSpecData>> UnlockedSpecs;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHumanComponent> HumanComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent = nullptr;

	void ApplyStartingUnlockedSpecs();
};
