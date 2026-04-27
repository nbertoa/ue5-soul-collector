#pragma once

#include "CoreMinimal.h"
#include "../Interfaces/HitInterface.h"
#include "../Items/Treasure.h"
#include "Chaos/ChaosGameplayEventDispatcher.h"
#include "GameFramework/Actor.h"
#include "BreakableActor.generated.h"

/** Custom log category for BreakableActor. */
DECLARE_LOG_CATEGORY_EXTERN(LogBreakableActor, Log, All);

/**
 * A destructible world prop that responds to weapon hits via IHitInterface.
 * On first hit, triggers a Chaos break event, plays a sound, and spawns
 * a random treasure from TreasureClasses. Subsequent hits are ignored
 * via the bBroken guard. Destroys itself after a short lifespan.
 */
UCLASS()
class SOULCOLLECTOR_API ABreakableActor : public AActor, public IHitInterface
{
	GENERATED_BODY()

public:
	ABreakableActor();

	void Tick(float DeltaTime) override;

	void GetHit_Implementation(const FVector& ImpactLocation,
	                           AActor* Hitter) override;

protected:
	void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UGeometryCollectionComponent> GeometryCollection;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCapsuleComponent> Capsule;

#pragma region BreakEvent

	UFUNCTION()
	void OnBreak(const FChaosBreakEvent& BreakEvent);

	/** Guard to ensure the actor only responds to the first hit. */
	bool bBroken{ false };

	void PlayBreakSound();

	UPROPERTY(EditDefaultsOnly, Category = Break)
	TObjectPtr<USoundBase> BreakSound;

#pragma endregion BreakEvent

#pragma region Treasure

	/** Returns a randomly selected class from TreasureClasses. */
	const TSubclassOf<ATreasure>& GetRandomTreasureClass() const;

	/** Spawns a random treasure above the actor's location. */
	void SpawnTreasure();

	/** Pool of treasure classes to randomly pick from on break. */
	UPROPERTY(EditAnywhere, Category = Pickup)
	TArray<TSubclassOf<ATreasure>> TreasureClasses;

	/** Vertical offset above the actor's origin where treasure spawns (cm). */
	UPROPERTY(EditAnywhere, Category = Pickup)
	float TreasureZOffset{ 75.0f };

#pragma endregion Treasure
};
