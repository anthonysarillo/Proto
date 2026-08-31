// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "ProtoTalentsMenu.generated.h"

class UProtoTalentData;
class UProtoTalentEntry;
class UProtoConfirmationPopup;
class UScrollBox;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoTalentChangesAccepted);

UCLASS()
class PROTO_API UProtoTalentsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Talent")
	void SetTalentComponent(UProtoTalentComponent* NewTalentComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Talent")
	void RefreshTalents();

	UPROPERTY(BlueprintAssignable, Category="Proto|UI|Talent")
	FOnProtoTalentChangesAccepted OnTalentChangesAccepted;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent")
	TSubclassOf<UProtoTalentEntry> TalentEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	FMargin TalentEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	TEnumAsByte<EHorizontalAlignment> TalentEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent|Entries")
	TEnumAsByte<EVerticalAlignment> TalentEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|UI|Talent", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoConfirmationPopup> ConfirmationPopupClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent", meta=(AllowPrivateAccess="true"))
	FText AcceptTalentChangesMessage = NSLOCTEXT("ProtoTalentsMenu", "AcceptTalentChangesMessage", "Accept these talent changes?");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent", meta=(AllowPrivateAccess="true"))
	FText ConfirmText = NSLOCTEXT("ProtoTalentsMenu", "ConfirmText", "Yes");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Talent", meta=(AllowPrivateAccess="true"))
	FText CancelText = NSLOCTEXT("ProtoTalentsMenu", "CancelText", "No");

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> AvailableTalentPointsText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> TalentScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TalentDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoTalentComponent> TalentComponent;

	TMap<UProtoTalentData*, int32> PendingTalentDeltas;

	UPROPERTY(Transient)
	int32 PendingAvailableTalentPoints = 0;

	UPROPERTY(Transient)
	int32 PendingAvailableSpecializedTalentPicks = 0;

	UPROPERTY(Transient)
	bool bApplyingPendingTalentChanges = false;

	UFUNCTION()
	void HandleTalentsChanged();

	UFUNCTION()
	void HandleTalentPointsChanged(int32 AvailableTalentPoints);

	UFUNCTION()
	void HandleTalentEntryHovered(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleTalentEntryPlusClicked(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleTalentEntryMinusClicked(UProtoTalentData* TalentData);

	UFUNCTION()
	void HandleAcceptTalentChangesConfirmed();

	UFUNCTION()
	void HandleAcceptTalentChangesCanceled();

	void BindTalentComponent(UProtoTalentComponent* NewTalentComponent);
	void RefreshAvailableTalentPoints();
	void ResetPendingTalentChanges();
	void ShowAcceptTalentChangesPopup();
	int32 GetPendingDelta(UProtoTalentData* TalentData) const;
	int32 GetDisplayedTalentValue(const FProtoTalentValue& TalentValue) const;
};
