// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoRespectComponent.generated.h"

UENUM(BlueprintType)
enum class EProtoRespectStanding : uint8
{
	Evil,
	Low,
	Neutral,
	High,
	Utmost
};

USTRUCT(BlueprintType)
struct FProtoSavedRespectState
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Respect")
	int32 Respect = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProtoRespectChanged, int32, Respect);

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoRespectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoRespectComponent();
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Respect")
	FOnProtoRespectChanged OnRespectChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Respect")
	int32 GetRespect() const { return Respect; }

	UFUNCTION(BlueprintPure, Category="Proto|Respect")
	EProtoRespectStanding GetStanding() const;

	UFUNCTION(BlueprintPure, Category="Proto|Respect")
	static EProtoRespectStanding GetStandingForRespect(int32 RespectValue);

	UFUNCTION(BlueprintPure, Category="Proto|Respect")
	static FText GetStandingText(EProtoRespectStanding Standing);

	UFUNCTION(BlueprintCallable, Category="Proto|Respect")
	void SetRespect(int32 NewRespect);

	UFUNCTION(BlueprintCallable, Category="Proto|Respect")
	void AddRespect(int32 RespectDelta);

	UFUNCTION(BlueprintCallable, Category="Proto|Respect")
	FProtoSavedRespectState MakeSaveData() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Respect")
	void ApplySaveData(const FProtoSavedRespectState& SaveData);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Respect", meta=(AllowPrivateAccess="true", ClampMin="-1000", ClampMax="1000"))
	int32 Respect = 0;
};
