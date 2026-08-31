// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "ProtoDataValidationLibrary.generated.h"

USTRUCT(BlueprintType)
struct FProtoDataValidationResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|Data Validation")
	int32 CheckedAssetCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Data Validation")
	int32 WarningCount = 0;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Data Validation")
	TArray<FText> Warnings;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Data Validation")
	bool bPassed = true;
};

UCLASS()
class PROTO_API UProtoDataValidationLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Data Validation")
	static TArray<FText> ValidateProtoDataAsset(const UObject* DataAsset);

	UFUNCTION(BlueprintCallable, Category="Proto|Data Validation")
	static FProtoDataValidationResult ValidateAllProtoDataAssets();

	UFUNCTION(BlueprintCallable, Category="Proto|Data Validation", meta=(WorldContext="WorldContextObject"))
	static FProtoDataValidationResult ValidateAllProtoDataAndCurrentWorld(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category="Proto|Data Validation")
	static FProtoDataValidationResult ValidateProtoDataAssetsInPath(FName PackagePath);

private:
	static bool IsSupportedProtoDataAsset(const UObject* DataAsset);
};
