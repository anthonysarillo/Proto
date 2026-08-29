// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "ProtoCurrencyPickup.generated.h"

class UProtoContactableComponent;
class UProtoCrimeData;
class UProtoEventData;
class UProtoTribeData;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PROTO_API AProtoCurrencyPickup : public AActor
{
	GENERATED_BODY()

public:
	AProtoCurrencyPickup();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<USphereComponent> ContactCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UStaticMeshComponent> CurrencyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Components", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoContactableComponent> ContactableComponent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup", meta=(AllowPrivateAccess="true", ClampMin="1"))
	int32 CurrencyAmount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup", meta=(AllowPrivateAccess="true"))
	FText DisplayName = NSLOCTEXT("ProtoCurrencyPickup", "DefaultDisplayName", "Currency");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup", meta=(AllowPrivateAccess="true"))
	FText PickupActionText = NSLOCTEXT("ProtoCurrencyPickup", "DefaultPickupActionText", "E) Take");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup", meta=(AllowPrivateAccess="true"))
	bool bDestroyOnContact = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Events", meta=(AllowPrivateAccess="true"))
	TObjectPtr<UProtoEventData> EventToRecordOnPickup = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Ownership", meta=(AllowPrivateAccess="true"))
	bool bOwned = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FGameplayTag OwnerTribe;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoTribeData> OwnerTribeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FText IllegalPickupActionText = NSLOCTEXT("ProtoCurrencyPickup", "DefaultIllegalPickupActionText", "E) Steal");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Ownership", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	FText IllegalPromptDetailText = NSLOCTEXT("ProtoCurrencyPickup", "DefaultIllegalPromptDetailText", "Owned");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoCrimeData> CrimeData = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> EventToRecordOnIllegalPickup = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> WitnessedCrimeEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	TObjectPtr<UProtoEventData> UnwitnessedCrimeEvent = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned", ClampMin="0"))
	float CrimeWitnessRadius = 1600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	bool bCrimeRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Crime", meta=(AllowPrivateAccess="true", EditCondition="bOwned"))
	bool bAlertWitnessesOnCrime = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Physics", meta=(AllowPrivateAccess="true"))
	bool bSimulatePhysics = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|CurrencyPickup|Physics", meta=(AllowPrivateAccess="true"))
	bool bIgnorePawnCollisionWhileSimulating = true;

	void ApplyCurrencyContactInfo();
	void ApplyCurrencyPhysics();

	UFUNCTION()
	void HandleContacted(UProtoContactableComponent* ContactedComponent, AActor* ContactingActor);
};
