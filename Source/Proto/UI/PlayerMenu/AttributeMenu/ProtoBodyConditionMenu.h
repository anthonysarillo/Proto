// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Combat/ProtoDamageTypes.h"
#include "ProtoBodyConditionMenu.generated.h"

class AProtoCharacter;
class UProtoBodyConditionEntry;
class UProtoBodyPartHealPopup;
class UProtoInventoryComponent;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoBodyConditionMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Body")
	void SetObservedCharacter(AProtoCharacter* NewObservedCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Body")
	void RefreshBodyPartValues();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> BodyPartsScrollBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Body", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoBodyConditionEntry> BodyConditionEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Body", meta=(AllowPrivateAccess="true"))
	FMargin BodyPartEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Body", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EHorizontalAlignment> BodyPartEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Body", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<EVerticalAlignment> BodyPartEntryVerticalAlignment = VAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Body|Popup", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UProtoBodyPartHealPopup> BodyPartHealPopupClass;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> ObservedCharacter;

	UPROPERTY(Transient)
	EProtoBodyPart PendingHealBodyPart = EProtoBodyPart::None;

	UPROPERTY(Transient)
	TObjectPtr<UProtoBodyPartHealPopup> ActiveBodyPartHealPopup;

	UFUNCTION()
	void HandleObservedBodyPartConditionChanged(AProtoCharacter* DamagedCharacter, EProtoBodyPart BodyPart, float NewCondition);

	UFUNCTION()
	void HandleBodyPartRightClicked(EProtoBodyPart BodyPart);

	UFUNCTION()
	void HandleHealWithFirstAidKit();

	UFUNCTION()
	void HandleHealWithMender();

	UFUNCTION()
	void HandleHealCanceled();

	FText MakeBodyPartDisplayText(EProtoBodyPart BodyPart) const;
	void AddBodyPartEntry(EProtoBodyPart BodyPart);
	void ShowBodyPartHealPopup(EProtoBodyPart BodyPart);
	UProtoInventoryComponent* GetObservedInventoryComponent() const;
	void QueueBodyConditionMessage(const FText& Message) const;
	void UnbindObservedCharacter();
};
