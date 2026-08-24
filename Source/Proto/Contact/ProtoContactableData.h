// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Contact/ProtoContactTypes.h"
#include "Engine/DataAsset.h"
#include "ProtoContactableData.generated.h"

class UProtoEventData;

UCLASS(BlueprintType)
class PROTO_API UProtoContactableData : public UDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Contact|Validation")
	TArray<FText> ValidateData() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	FName ContactableId = NAME_None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	EProtoContactableType ContactableType = EProtoContactableType::None;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	FText DisplayName = NSLOCTEXT("ProtoContact", "DefaultContactableName", "Contactable");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	FText ActionText = NSLOCTEXT("ProtoContact", "DefaultContactableAction", "E) Contact");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	FText PromptDetailText;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact")
	bool bCanContact = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Proto|Contact|Events")
	TObjectPtr<UProtoEventData> EventToRecordOnContact = nullptr;
};
