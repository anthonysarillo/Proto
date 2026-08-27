// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoTimeAdvancePopup.generated.h"

class UButton;
class UTextBlock;

UENUM(BlueprintType)
enum class EProtoTimeAdvanceMode : uint8
{
	Wait,
	Sleep
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoTimeAdvancePopupClosed);

UCLASS()
class PROTO_API UProtoTimeAdvancePopup : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|TimeAdvance")
	FOnProtoTimeAdvancePopupClosed OnPopupClosed;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|TimeAdvance")
	void OpenTimeAdvancePopup(EProtoTimeAdvanceMode NewMode);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|TimeAdvance")
	void SetSelectedHours(int32 NewSelectedHours);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HoursText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CurrentTimeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ResultTimeText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MinusHourButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> PlusHourButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="24"))
	int32 MinHours = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="24"))
	int32 MaxHours = 24;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true"))
	FText WaitTitleText = NSLOCTEXT("ProtoTimeAdvancePopup", "WaitTitle", "Wait");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true"))
	FText SleepTitleText = NSLOCTEXT("ProtoTimeAdvancePopup", "SleepTitle", "Sleep");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true"))
	FText CurrentTimeLabelText = NSLOCTEXT("ProtoTimeAdvancePopup", "CurrentTimeLabel", "Now: {0}");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|TimeAdvance", meta=(AllowPrivateAccess="true"))
	FText ResultTimeLabelText = NSLOCTEXT("ProtoTimeAdvancePopup", "ResultTimeLabel", "After: {0}");

	EProtoTimeAdvanceMode Mode = EProtoTimeAdvanceMode::Wait;
	int32 SelectedHours = 1;

	UFUNCTION()
	void HandleMinusHourClicked();

	UFUNCTION()
	void HandlePlusHourClicked();

	UFUNCTION()
	void HandleConfirmClicked();

	UFUNCTION()
	void HandleCancelClicked();

	void RefreshPopup();
	void ClosePopup();
	FText FormatTimeFromTotalHours(float TotalHours) const;
};
