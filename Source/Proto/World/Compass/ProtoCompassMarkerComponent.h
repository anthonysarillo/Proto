// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ProtoCompassMarkerComponent.generated.h"

class AProtoPlayer;
class UProtoCompassComponent;

UCLASS(ClassGroup=(Proto), meta=(BlueprintSpawnableComponent))
class PROTO_API UProtoCompassMarkerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UProtoCompassMarkerComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void RegisterCompassMarker();

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void UnregisterCompassMarker();

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void SetCompassMarkerEnabled(bool bNewEnabled);

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	bool IsCompassMarkerEnabled() const { return bEnabled; }

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	FName GetResolvedMarkerId() const;

	UFUNCTION(BlueprintPure, Category="Proto|Compass")
	FLinearColor GetMarkerColor() const { return MarkerColor; }

	UFUNCTION(BlueprintCallable, Category="Proto|Compass")
	void SetRegisterOnBeginPlay(bool bNewRegisterOnBeginPlay);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	FName MarkerId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	FLinearColor MarkerColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	bool bRegisterOnBeginPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	bool bRemoveOnEndPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Proto|Compass", meta=(AllowPrivateAccess="true"))
	bool bEnabled = true;

	UProtoCompassComponent* GetPlayerCompassComponent() const;
	AProtoPlayer* GetLocalProtoPlayer() const;
};
