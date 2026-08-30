// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoHumanComponent.h"
#include "ProtoCompassComponent.generated.h"

class AProtoPlayer;
class UProtoTalentData;

UENUM(BlueprintType)
enum class EProtoCompassMarkerType : uint8
{
	Regular,
	LocationUndiscovered,
	LocationDiscovered,
	Friendly,
	Hostile
};

USTRUCT(BlueprintType)
struct FProtoCompassMarker
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Compass")
	FName MarkerId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Compass")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Compass")
	TObjectPtr<AActor> SourceActor = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Compass")
	FLinearColor MarkerColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Proto|Compass")
	bool bEnabled = true;
};

USTRUCT(BlueprintType)
struct FProtoCompassMarkerViewData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	EProtoCompassMarkerType MarkerType = EProtoCompassMarkerType::Regular;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	FName MarkerId = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	TObjectPtr<AActor> SourceActor = nullptr;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	float Distance = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	float NormalizedOffset = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	FLinearColor MarkerColor = FLinearColor::White;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	bool bUseMarkerColor = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	bool bBlink = false;

	UPROPERTY(BlueprintReadOnly, Category="Proto|Compass")
	bool bHollow = false;
};

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoCompassComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoCompassComponent();

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void AddOrUpdateCompassMarker(FName MarkerId, FVector WorldLocation, FLinearColor MarkerColor = FLinearColor::White);

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void AddOrUpdateCompassActorMarker(FName MarkerId, AActor* SourceActor, FLinearColor MarkerColor = FLinearColor::White);

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void RemoveCompassMarker(FName MarkerId);

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void RemoveCompassMarkerForActor(AActor* SourceActor);

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void ClearCompassMarkers();

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void SetHostileCompassRangeModifier(float NewRangeModifier);

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void AddHostileCompassRangeModifier(float RangeModifierDelta);

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	float GetHostileDetectionRange() const;

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	float GetCompassHalfAngle() const { return CompassHalfAngle; }

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	TArray<FProtoCompassMarkerViewData> BuildCompassMarkerViewData() const;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Markers", meta=(AllowPrivateAccess="true"))
	TArray<FProtoCompassMarker> CompassMarkers;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Markers", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float CloseMarkerDistance = 750.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Markers", meta=(AllowPrivateAccess="true", ClampMin="1", ClampMax="180"))
	float CompassHalfAngle = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogCharacterMarkers = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Quest", meta=(AllowPrivateAccess="true"))
	bool bShowCurrentQuestObjectiveMarker = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Locations", meta=(AllowPrivateAccess="true"))
	bool bShowDiscoveredLocationMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Locations", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DiscoveredLocationMarkerRange = 5000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Locations", meta=(AllowPrivateAccess="true"))
	bool bShowUndiscoveredLocationMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Locations", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float UndiscoveredLocationMarkerRange = 5000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Map", meta=(AllowPrivateAccess="true"))
	bool bShowPlayerMapMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Map", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float PlayerMapMarkerRange = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float BaseHostileDetectionRange = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Characters", meta=(AllowPrivateAccess="true"))
	bool bShowFriendlyCharacterMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Characters", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float FriendlyCharacterMarkerRange = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Characters", meta=(AllowPrivateAccess="true"))
	bool bTreatVeryAggressiveCharactersAsHostileMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HostileDetectionRangeBonusPerNerve = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoTalentData> HostileDetectionTalent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float HostileDetectionRangeBonusPerTalentPoint = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true"))
	FLinearColor HostileMarkerColor = FLinearColor::Red;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Proto|Compass|Hostiles", meta=(AllowPrivateAccess="true"))
	float HostileRangeModifier = 0.f;

	AProtoPlayer* GetOwningProtoPlayer() const;
	bool IsActorActivelyTargetingPlayer(AActor* CandidateActor, const AProtoPlayer* Player) const;
	bool IsActorHostileToPlayer(AActor* CandidateActor, const AProtoPlayer* Player) const;
	void AddCharacterMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const;
	void AddCurrentQuestObjectiveMarker(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const;
	void AddDiscoveredLocationMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const;
	void AddPlayerMapMarkers(const AProtoPlayer* Player, TArray<FProtoCompassMarkerViewData>& MarkerViewData) const;
	bool MakeMarkerViewData(
		const AProtoPlayer* Player,
		FName MarkerId,
		AActor* SourceActor,
		const FVector& MarkerLocation,
		EProtoCompassMarkerType MarkerType,
		FLinearColor MarkerColor,
		bool bUseMarkerColor,
		bool bBlink,
		FProtoCompassMarkerViewData& OutViewData) const;
};
