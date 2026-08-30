// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Characters/Player/Components/ProtoRespectComponent.h"
#include "ProtoTribeComponent.generated.h"

class UProtoTribeData;

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoTribeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoTribeComponent();

	UFUNCTION(BlueprintCallable, Category="Proto|Tribe")
	void InitializeTribeDependencies(UProtoHonorComponent* NewHonorComponent, UProtoRespectComponent* NewRespectComponent);

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	TArray<UProtoTribeData*> GetKnownTribes() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Tribe")
	void SetKnownTribes(const TArray<UProtoTribeData*>& NewKnownTribes);

	UFUNCTION(BlueprintCallable, Category="Proto|Tribe")
	void AddKnownTribe(UProtoTribeData* TribeData);

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool IsKnownTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool IsAlliedWithTribe(const UProtoTribeData* SourceTribe, const UProtoTribeData* OtherTribe) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool IsHostileToTribe(const UProtoTribeData* SourceTribe, const UProtoTribeData* OtherTribe) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool IsHostileToPlayer(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool ShouldReportCrimeAgainstTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	bool ShouldAnswerCrimeAgainstTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	float GetVendorPriceMultiplierForTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	float GetVendorSellPriceMultiplierForTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	EProtoHonorStanding GetHonorStandingForTribe(const UProtoTribeData* TribeData) const;

	UFUNCTION(BlueprintPure, Category="Proto|Tribe")
	EProtoRespectStanding GetRespectStanding() const;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Tribe", meta=(AllowPrivateAccess="true"))
	TArray<TObjectPtr<UProtoTribeData>> DefaultKnownTribes;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UProtoTribeData>> KnownTribes;

	UPROPERTY(Transient)
	TObjectPtr<UProtoHonorComponent> HonorComponent;

	UPROPERTY(Transient)
	TObjectPtr<UProtoRespectComponent> RespectComponent;

	void SortKnownTribes();
};
