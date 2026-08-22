// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ProtoRespectMenu.generated.h"

class UProgressBar;
class UProtoRespectComponent;
class UTextBlock;

UCLASS()
class PROTO_API UProtoRespectMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Respect")
	void SetRespectComponent(UProtoRespectComponent* NewRespectComponent);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|Respect")
	void RefreshRespect();

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RespectValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RespectStandingText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> RespectDescriptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> RespectProgressBar;

	UPROPERTY(Transient)
	TObjectPtr<UProtoRespectComponent> RespectComponent;

	UFUNCTION()
	void HandleRespectChanged(int32 Respect);

	void BindRespectComponent(UProtoRespectComponent* NewRespectComponent);
};
