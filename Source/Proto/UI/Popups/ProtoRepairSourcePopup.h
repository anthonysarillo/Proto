// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Components/ProtoInventoryComponent.h"
#include "Components/SlateWrapperTypes.h"
#include "ProtoRepairSourcePopup.generated.h"

class UButton;
class UProtoEquipmentComponent;
class UProtoInventoryEntryWidget;
class UScrollBox;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoRepairSourcePopupSourceSelected, FProtoInventoryEntry, SourceInventoryEntry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoRepairSourcePopupCanceled);

UCLASS()
class PROTO_API UProtoRepairSourcePopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Popup")
	void ConfigureRepairSources(
		const TArray<FProtoInventoryEntry>& SourceInventoryEntries,
		TSubclassOf<UProtoInventoryEntryWidget> NewRepairSourceEntryClass,
		UProtoEquipmentComponent* NewEquipmentComponent);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoRepairSourcePopupSourceSelected OnSourceSelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Popup")
	FOnProtoRepairSourcePopupCanceled OnCanceled;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Popup|Entries")
	FMargin SourceEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Popup|Entries")
	TEnumAsByte<EHorizontalAlignment> SourceEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Popup|Entries")
	TEnumAsByte<EVerticalAlignment> SourceEntryVerticalAlignment = VAlign_Fill;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> RepairSourceScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(Transient)
	TSubclassOf<UProtoInventoryEntryWidget> RepairSourceEntryClass;

	UPROPERTY(Transient)
	TObjectPtr<UProtoEquipmentComponent> EquipmentComponent;

	UFUNCTION()
	void HandleSourceEntryClicked(FProtoInventoryEntry SourceInventoryEntry);

	UFUNCTION()
	void HandleCancelButtonClicked();
};
