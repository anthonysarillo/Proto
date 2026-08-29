// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ProtoAnimNotifyState_MeleeHitTrace.generated.h"

class UProtoWeaponData;

struct FProtoMeleeHitTraceState
{
	FVector PreviousTraceLocation = FVector::ZeroVector;
	bool bHasPreviousTraceLocation = false;
	TArray<TWeakObjectPtr<AActor>> HitActors;
};

UCLASS(DisplayName="Proto Melee Hit Trace")
class PROTO_API UProtoAnimNotifyState_MeleeHitTrace : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	virtual void NotifyBegin(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float TotalDuration,
		const FAnimNotifyEventReference& EventReference) override;

	virtual void NotifyTick(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		float FrameDeltaTime,
		const FAnimNotifyEventReference& EventReference) override;

	virtual void NotifyEnd(
		USkeletalMeshComponent* MeshComp,
		UAnimSequenceBase* Animation,
		const FAnimNotifyEventReference& EventReference) override;

	virtual FString GetNotifyName_Implementation() const override;

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit", meta=(AllowPrivateAccess="true"))
	FName TraceSocketName = "hand_r";

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float SphereRadius = 18.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit", meta=(AllowPrivateAccess="true"))
	TEnumAsByte<ECollisionChannel> TraceChannel = ECC_Pawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit|Damage", meta=(AllowPrivateAccess="true", ClampMin="0"))
	float DamageMultiplier = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit|Debug", meta=(AllowPrivateAccess="true"))
	bool bDrawDebugTrace = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Melee Hit|Debug", meta=(AllowPrivateAccess="true"))
	bool bLogHits = true;

	TMap<TWeakObjectPtr<USkeletalMeshComponent>, FProtoMeleeHitTraceState> ActiveTraceStates;

	FVector GetTraceLocation(const USkeletalMeshComponent* MeshComp) const;
	bool HasAlreadyHitActor(const FProtoMeleeHitTraceState& TraceState, const AActor* Actor) const;
	void ApplyHit(USkeletalMeshComponent* MeshComp, FProtoMeleeHitTraceState& TraceState, const FHitResult& Hit) const;
	UProtoWeaponData* GetWeaponData(const AActor* AttackingActor) const;
};
