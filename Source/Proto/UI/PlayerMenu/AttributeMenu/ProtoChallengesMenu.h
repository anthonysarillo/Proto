// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoChallengesMenu.generated.h"

class UProtoChallengeComponent;
class UProtoChallengeData;
class UProtoChallengeEntry;
class UScrollBox;
class UTextBlock;

UCLASS()
class PROTO_API UProtoChallengesMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Challenge")
	void SetChallengeComponent(UProtoChallengeComponent* NewChallengeComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Challenge")
	void RefreshChallenges();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Challenge")
	TSubclassOf<UProtoChallengeEntry> ChallengeEntryClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Challenge|Entries")
	FMargin ChallengeEntryPadding = FMargin(0.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Challenge|Entries")
	TEnumAsByte<EHorizontalAlignment> ChallengeEntryHorizontalAlignment = HAlign_Fill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|Challenge|Entries")
	TEnumAsByte<EVerticalAlignment> ChallengeEntryVerticalAlignment = VAlign_Fill;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> ChallengeScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ChallengeDescriptionText;

	UPROPERTY(Transient)
	TObjectPtr<UProtoChallengeComponent> ChallengeComponent;

	UFUNCTION()
	void HandleChallengesChanged();

	UFUNCTION()
	void HandleChallengeEntryHovered(UProtoChallengeData* ChallengeData);

	void BindChallengeComponent(UProtoChallengeComponent* NewChallengeComponent);
};
