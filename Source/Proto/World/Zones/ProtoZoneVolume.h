// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Types/ProtoWorldStatusTypes.h"
#include "ProtoZoneVolume.generated.h"

class AProtoPlayer;
class UBoxComponent;
class UProtoAccessData;
class UProtoCrimeData;
class UProtoEventData;
class UProtoTribeData;

UCLASS()
class PROTO_API AProtoZoneVolume : public AActor
{
	GENERATED_BODY()

public:
	AProtoZoneVolume();

	virtual void BeginPlay() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|Zone|Components")
	TObjectPtr<UBoxComponent> ZoneBox;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone")
	bool bZoneEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status")
	bool bShowWorldStatusWhileInside = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status", meta=(EditCondition="bShowWorldStatusWhileInside"))
	EProtoWorldStatusType WorldStatusType = EProtoWorldStatusType::Trespassing;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status", meta=(EditCondition="bShowWorldStatusWhileInside"))
	FText WorldStatusText = NSLOCTEXT("ProtoZone", "DefaultTrespassingStatus", "TRESSPASSING");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status", meta=(EditCondition="bShowWorldStatusWhileInside"))
	FLinearColor WorldStatusColor = FLinearColor(1.f, 0.f, 0.f, 1.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status", meta=(EditCondition="bShowWorldStatusWhileInside"))
	int32 WorldStatusPriority = 50;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Status|Style", meta=(EditCondition="bShowWorldStatusWhileInside"))
	FProtoWorldStatusTextStyle WorldStatusTextStyle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Access")
	TObjectPtr<UProtoAccessData> AccessData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Ownership")
	FGameplayTag OwnerTribe;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Ownership")
	TObjectPtr<UProtoTribeData> OwnerTribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Crime")
	TObjectPtr<UProtoCrimeData> CrimeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Zone|Events")
	TObjectPtr<UProtoEventData> EventToRecordOnEnter = nullptr;

private:
	UFUNCTION()
	void HandleZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex);

	bool IsPlayerAllowedInZone(AProtoPlayer* Player) const;
	void ApplyZoneStatus(AProtoPlayer* Player);
	void ClearZoneStatus(AProtoPlayer* Player);
	void RecordEnterEvent(AProtoPlayer* Player);
};
