// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Combat/ProtoDamageTypes.h"
#include "ProtoBodyConditionMenu.generated.h"

class AProtoCharacter;
class UTextBlock;

UCLASS()
class PROTO_API UProtoBodyConditionMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Body")
	void SetObservedCharacter(AProtoCharacter* NewObservedCharacter);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Body")
	void RefreshBodyPartValues();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> HeadConditionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TorsoConditionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LeftArmConditionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RightArmConditionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> LeftLegConditionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RightLegConditionText;

	UPROPERTY(Transient)
	TObjectPtr<AProtoCharacter> ObservedCharacter;

	void SetBodyPartDisplay(UTextBlock* ValueText, EProtoBodyPart BodyPart) const;
};
