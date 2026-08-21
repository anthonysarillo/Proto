// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoSaveEntry.generated.h"

class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoSaveEntrySelected, const FProtoSaveMetadata&, SaveMetadata);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoSaveEntryRightClicked, const FProtoSaveMetadata&, SaveMetadata);

UCLASS()
class PROTO_API UProtoSaveEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Save")
	void SetSaveMetadata(const FProtoSaveMetadata& NewSaveMetadata);

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Save")
	FOnProtoSaveEntrySelected OnSaveEntrySelected;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Save")
	FOnProtoSaveEntryRightClicked OnSaveEntryRightClicked;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> SaveEntryButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SaveTypeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SaveNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SaveDetailText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FString SaveDateFormat = TEXT("%m/%d/%Y %I:%M %p");

	UPROPERTY(Transient)
	FProtoSaveMetadata SaveMetadata;

	UFUNCTION()
	void HandleSaveEntryButtonClicked();

	FText GetSlotTypeText() const;
	FText GetSaveNameText() const;
	FText GetSaveDetailText() const;
};
