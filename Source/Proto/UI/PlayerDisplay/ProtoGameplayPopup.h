// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoGameplayPopup.generated.h"

class UTextBlock;

USTRUCT(BlueprintType)
struct FProtoGameplayPopupMessage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|GameplayPopup")
	FText Message;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|GameplayPopup", meta=(ClampMin="0.1"))
	float DisplayTime = 4.f;
};

UCLASS()
class PROTO_API UProtoGameplayPopup : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void QueueGameplayMessage(const FText& Message, float DisplayTimeOverride = -1.f);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|GameplayPopup")
	void ClearGameplayMessages();

protected:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|GameplayPopup")
	void K2_OnGameplayPopupShown(const FText& Message);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|GameplayPopup")
	void K2_OnGameplayPopupHidden();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> GameplayPopupText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|GameplayPopup", meta=(AllowPrivateAccess="true", ClampMin="0.1"))
	float DefaultDisplayTime = 4.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|UI|GameplayPopup", meta=(AllowPrivateAccess="true"))
	bool bHideWidgetWhenEmpty = true;

	UPROPERTY()
	TArray<FProtoGameplayPopupMessage> MessageQueue;

	FTimerHandle CurrentMessageTimerHandle;
	bool bShowingMessage = false;

	void ShowNextMessage();
	void HideCurrentMessage();
};
