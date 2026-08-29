// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "ProtoCrimeFunctionLibrary.generated.h"

class UProtoEventData;

USTRUCT(BlueprintType)
struct FProtoCrimeReportResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|Crime")
	bool bCrimeRecorded = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Crime")
	bool bWasWitnessed = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Crime")
	int32 WitnessCount = 0;
};

UCLASS()
class PROTO_API UProtoCrimeFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Proto|Crime", meta=(WorldContext="WorldContextObject", ClampMin="0"))
	static FProtoCrimeReportResult ReportCrime(
		UObject* WorldContextObject,
		AActor* CriminalActor,
		AActor* CrimeTargetActor,
		FGameplayTag OwnerTribe,
		UProtoEventData* WitnessedEvent,
		UProtoEventData* UnwitnessedEvent,
		float WitnessRadius = 1600.f,
		bool bRequireLineOfSight = true,
		bool bAlertWitnesses = true);

	UFUNCTION(BlueprintPure, Category="Proto|Crime")
	static FGameplayTag GetActorTribeTag(const AActor* Actor);

private:
	static bool CanWitnessCrime(const AActor* WitnessActor, const AActor* CriminalActor, const AActor* CrimeTargetActor, FGameplayTag OwnerTribe, float WitnessRadius, bool bRequireLineOfSight);
	static bool HasLineOfSightToCrime(const AActor* WitnessActor, const AActor* CriminalActor, const AActor* CrimeTargetActor);
	static void RecordCrimeEvent(AActor* CriminalActor, AActor* CrimeTargetActor, UProtoEventData* EventData);
	static void AlertWitness(AActor* WitnessActor, AActor* CriminalActor);
};
