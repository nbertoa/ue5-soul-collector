#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Treasure.generated.h"

/**
 * A gold treasure item spawned from breakable actors.
 * Adds a configurable gold amount to the player's attribute component on pickup.
 */
UCLASS()
class SOULCOLLECTOR_API ATreasure : public AItem
{
	GENERATED_BODY()

protected:
	void BeginPlay() override;

#pragma region SphereCollision

	void OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                   AActor* OtherActor,
	                                   UPrimitiveComponent* OtherComp,
	                                   int32 OtherBodyIndex,
	                                   bool bFromSweep,
	                                   const FHitResult& SweepResult) override;

	void OnSphereCollisionEndOverlap(UPrimitiveComponent* OverlappedComponent,
	                                 AActor* OtherActor,
	                                 UPrimitiveComponent* OtherComp,
	                                 int32 OtherBodyIndex) override;

#pragma endregion SphereCollision

private:
	/** Gold added to the player's gold count on pickup. */
	UPROPERTY(EditDefaultsOnly, Category = Pickup)
	int32 Gold{ 5 };
};
