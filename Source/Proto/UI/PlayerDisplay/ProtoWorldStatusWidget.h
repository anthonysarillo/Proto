// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Types/ProtoWorldStatusTypes.h"
#include "ProtoWorldStatusWidget.generated.h"

class UBorder;
class UTextBlock;

UCLASS()
class PROTO_API UProtoWorldStatusWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void SetWorldStatus(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor);

	void SetWorldStatusWithStyle(
		const FText& StatusText,
		EProtoWorldStatusType StatusType,
		FLinearColor StatusColor,
		const FProtoWorldStatusTextStyle& TextStyle);

	UFUNCTION(BlueprintCallable, Category="Proto|UI|WorldStatus")
	void ClearWorldStatus();

protected:
	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|WorldStatus")
	void K2_OnWorldStatusShown(const FText& StatusText, EProtoWorldStatusType StatusType, FLinearColor StatusColor);

	UFUNCTION(BlueprintImplementableEvent, Category="Proto|UI|WorldStatus")
	void K2_OnWorldStatusHidden();

private:
	void CaptureDefaultStatusTextStyle();
	void RestoreDefaultStatusTextStyle();
	void ApplyStatusTextStyle(const FProtoWorldStatusTextStyle& TextStyle);

	bool bDefaultStatusTextStyleCaptured = false;
	FSlateFontInfo DefaultStatusTextFont;
	FSlateColor DefaultStatusTextColor;
	FVector2D DefaultStatusTextShadowOffset = FVector2D::ZeroVector;
	FLinearColor DefaultStatusTextShadowColor = FLinearColor::Transparent;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UBorder> StatusBorder;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> StatusTextBlock;
};
