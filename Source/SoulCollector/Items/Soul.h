#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Soul.generated.h"

/** Custom log category for the Soul item. */
DECLARE_LOG_CATEGORY_EXTERN(LogSoul, Log, All);

/**
 * A soul item dropped by enemies on death.
 * Drifts upward from spawn until it reaches a target Z height
 * determined by a downward line trace against the world geometry.
 * Collected on overlap with the player character.
 */
UCLASS()
class SOULCOLLECTOR_API ASoul : public AItem
{
	GENERATED_BODY()

public:
	void Tick(float DeltaTime) override;

protected:
	void BeginPlay() override;

	void OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                   AActor* OtherActor,
	                                   UPrimitiveComponent* OtherComp,
	                                   int32 OtherBodyIndex,
	                                   bool bFromSweep,
	                                   const FHitResult& SweepResult) override;

private:
	/** Determines the target hover height via a downward line trace. */
	void InitDesiredZ();

	/** Target Z world position the soul drifts toward after spawning. */
	double DesiredZ{ 0.0 };

	/** Upward drift speed in cm/s while the soul hasn't reached DesiredZ. */
	float DriftRate{ -30.0f };
};
