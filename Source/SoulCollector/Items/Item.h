#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemState.h"
#include "Item.generated.h"

/** Custom log category for the Item base class. */
DECLARE_LOG_CATEGORY_EXTERN(LogItem, Log, All);

/**
 * Base class for all collectible world items.
 * Provides hovering sine-wave movement, sphere overlap detection,
 * Niagara effects, and pickup sounds.
 * Subclasses override Take/Drop and the overlap callbacks to implement
 * their specific pickup behavior.
 */
UCLASS()
class SOULCOLLECTOR_API AItem : public AActor
{
	GENERATED_BODY()

public:
	AItem();

	void Tick(float DeltaTime) override;

	/** Returns the item's static mesh component. */
	UStaticMeshComponent* GetMesh() const { return ItemMesh.Get(); }

	/** Called when a character takes the item. Disables collision and effects. */
	virtual void Take(class ABaseCharacter* BaseCharacter);

	/** Called when a character drops the item. Re-enables collision and effects. */
	virtual void Drop(class ABaseCharacter* BaseCharacter);

	FORCEINLINE bool IsTaken() const { return ItemState == EItemState::EIS_Taken; }

protected:
	void BeginPlay() override;

#pragma region SphereCollision

	UFUNCTION()
	virtual void OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                                            AActor* OtherActor,
	                                            UPrimitiveComponent* OtherComp,
	                                            int32 OtherBodyIndex,
	                                            bool bFromSweep,
	                                            const FHitResult& SweepResult);

	UFUNCTION()
	virtual void OnSphereCollisionEndOverlap(UPrimitiveComponent* OverlappedComponent,
	                                          AActor* OtherActor,
	                                          UPrimitiveComponent* OtherComp,
	                                          int32 OtherBodyIndex);

#pragma endregion SphereCollision

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> ItemMesh;

#pragma region Effects

	void EnableItemEffect();
	void DisableItemEffect();

	/** Persistent Niagara effect attached to the item while it hovers. */
	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraComponent> ItemEffect;

	/** One-shot Niagara effect spawned at pickup location. */
	void SpawnPickupEffect();

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> PickupEffect;

#pragma endregion Effects

#pragma region Sounds

	void PlayPickupSound();

	UPROPERTY(EditDefaultsOnly, Category = Pickup)
	TObjectPtr<USoundBase> PickupSound;

#pragma endregion Sounds

private:
	EItemState ItemState{ EItemState::EIS_Hovering };

#pragma region SphereCollision

	void EnableSphereCollision();
	void DisableSphereCollision();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> SphereCollision;

#pragma endregion SphereCollision

#pragma region Movement

	/** Returns the sine value scaled by Amplitude and Frequency. */
	float TransformedSin();

	/** Returns the cosine value scaled by Amplitude and Frequency. */
	float TransformedCos();

	/** Accumulated time used for the sine-wave hover calculation. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float RunningTime{ 0.0f };

	/** Vertical displacement amplitude of the hover animation in cm. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters",
	          meta = (AllowPrivateAccess = "true"))
	float Amplitude{ 0.5f };

	/** Oscillation speed multiplier of the hover animation. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sine Parameters",
	          meta = (AllowPrivateAccess = "true"))
	float Frequency{ 5.0f };

#pragma endregion Movement
};
