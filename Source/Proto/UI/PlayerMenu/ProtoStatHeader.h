// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoStatHeader.generated.h"

class AProtoCharacter;
class UBorder;
class UTextBlock;

UENUM(BlueprintType)
enum class EProtoStatHeaderMode : uint8
{
	None,
	Attribute,
	Inventory,
	Info
};

UCLASS()
class PROTO_API UProtoStatHeader : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetOwningProtoCharacter(AProtoCharacter* NewOwningCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetHeaderMode(EProtoStatHeaderMode NewHeaderMode);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetBackpackStats(float Backpack, float BackpackMax);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Stats")
	void SetCurrency(int32 Currency);

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> StatHeaderBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> LevelBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> HealthBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HealthText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> ExperienceBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ExperienceText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> BackpackBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> BackpackText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> DamageResistanceBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DamageResistanceText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> DamageThresholdBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> DamageThresholdText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> CurrencyBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CurrencyText;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> OwningCharacter;

	UPROPERTY(Transient)
	EProtoStatHeaderMode HeaderMode = EProtoStatHeaderMode::Inventory;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Stats|Performance", meta=(AllowPrivateAccess="true", ClampMin="0.01"))
	float RefreshRate = 0.25f;

	FTimerHandle RefreshTimerHandle;

	void RefreshStats();
	void RefreshAttributeStats();
	void RefreshInventoryStats();
	void ShowAttributeTexts();
	void ShowInventoryTexts();
	void HideAllTexts();
	static void SetTextVisibility(UTextBlock* TextBlock, ESlateVisibility NewVisibility);
	static void SetBorderVisibility(UBorder* Border, ESlateVisibility NewVisibility);
};
