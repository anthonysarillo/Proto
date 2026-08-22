// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoHonorMenu.generated.h"

class UProtoHonorComponent;
class UProtoHonorEntry;
class UProtoTribeData;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoHonorMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Honor")
	void SetHonorComponent(UProtoHonorComponent* NewHonorComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Honor")
	void RefreshHonor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Honor")
	TSubclassOf<UProtoHonorEntry> HonorEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Honor|Entries")
	FMargin HonorEntryPadding = FMargin(0.f);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> HonorScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedTribeNameText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedHonorText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> SelectedHonorDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHonorComponent> HonorComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTribeData> SelectedTribeData;

	UFUNCTION()
	void HandleHonorChanged();

	UFUNCTION()
	void HandleHonorEntryClicked(UProtoTribeData* TribeData);

	void BindHonorComponent(UProtoHonorComponent* NewHonorComponent);
	void SetSelectedTribe(UProtoTribeData* TribeData);
	void ClearSelectedTribe();
	void RefreshSelectedTribeInfo();
};
