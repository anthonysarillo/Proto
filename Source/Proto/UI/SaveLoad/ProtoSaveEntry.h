// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/ProtoSaveTypes.h"
#include "ProtoSaveEntry.generated.h"

class UButton;
class UImage;
class UTextBlock;
class UTexture2D;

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
	TObjectPtr<UImage> SaveScreenshotImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PlayerNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PlayerLevelText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PlayTimeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SaveLabelText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LocationText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText PlayerLevelFormat = NSLOCTEXT("ProtoSave", "SaveEntryPlayerLevelFormat", "Level {0}");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	FText EmptyLocationText = NSLOCTEXT("ProtoSave", "SaveEntryUnknownLocation", "Unknown Location");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Save", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UTexture2D> DefaultScreenshotTexture;

	UPROPERTY(Transient)
	FProtoSaveMetadata SaveMetadata;

	UFUNCTION()
	void HandleSaveEntryButtonClicked();

	FText GetSlotTypeText() const;
	FText GetPlayerLevelText() const;
	FText GetPlayTimeText() const;
	FText GetLocationText() const;
};
