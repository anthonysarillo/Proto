// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoHonorComponent.generated.h"

class UProtoTribeData;

UENUM(BlueprintType)
enum class EProtoHonorStanding : uint8
{
	Hated,
	Disliked,
	Neutral,
	Liked,
	Loved
};

USTRUCT(BlueprintType)
struct FProtoTribeHonorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Honor")
	TObjectPtr<UProtoTribeData> TribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Honor", meta=(ClampMin="-100", ClampMax="100"))
	int32 Honor = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedTribeHonorValue
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Honor")
	TSoftObjectPtr<UProtoTribeData> TribeData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Honor")
	int32 Honor = 0;
};

USTRUCT(BlueprintType)
struct FProtoSavedHonorState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Honor")
	TArray<FProtoSavedTribeHonorValue> Tribes;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoHonorChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnProtoTribeHonorChanged, UProtoTribeData*, TribeData, int32, Honor);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoHonorComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoHonorComponent();
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Honor")
	FOnProtoHonorChanged OnHonorChanged;

	UPROPERTY(BlueprintAssignable, Category="Proto|Honor")
	FOnProtoTribeHonorChanged OnTribeHonorChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Honor")
	const TArray<FProtoTribeHonorState>& GetTribeHonors() const { return TribeHonors; }

	UFUNCTION(BlueprintPure, Category="Proto|Honor")
	int32 GetHonorForTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Honor")
	EProtoHonorStanding GetStandingForTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Honor")
	static EProtoHonorStanding GetStandingForHonor(int32 Honor);

	UFUNCTION(BlueprintPure, Category="Proto|Honor")
	static FText GetStandingText(EProtoHonorStanding Standing);

	UFUNCTION(BlueprintCallable, Category="Proto|Honor")
	void SetHonorForTribe(UProtoTribeData* TribeData, int32 NewHonor);

	UFUNCTION(BlueprintCallable, Category="Proto|Honor")
	void AddHonorForTribe(UProtoTribeData* TribeData, int32 HonorDelta);

	UFUNCTION(BlueprintCallable, Category="Proto|Honor")
	FProtoSavedHonorState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Honor")
	void ApplySaveData(const FProtoSavedHonorState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Honor", meta=(AllowPrivateAccess="true"))
	TArray<FProtoTribeHonorState> TribeHonors;

	void SortTribes();
	int32 FindTribeIndex(const UProtoTribeData* TribeData) const;
	FProtoTribeHonorState& FindOrAddTribe(UProtoTribeData* TribeData);
};
