// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ProtoItemValueFunctionLibrary.generated.h"

class UProtoItemData;

UCLASS()
class PROTO_API UProtoItemValueFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Proto|Item|Value")
	static int32 CalculateInventoryEntryValue(const FProtoInventoryEntry& InventoryEntry);

	UFUNCTION(BlueprintPure, Category="Proto|Item|Value")
	static int32 CalculateItemValue(const UProtoItemData* ItemData, float Condition = -1.f);

	UFUNCTION(BlueprintPure, Category="Proto|Item|Value")
	static FText MakeInventoryEntryDetailText(const FProtoInventoryEntry& InventoryEntry);

	UFUNCTION(BlueprintPure, Category="Proto|Item|Value")
	static FText MakeItemDetailText(const UProtoItemData* ItemData, int32 Quantity = 1, float Condition = -1.f);
};
