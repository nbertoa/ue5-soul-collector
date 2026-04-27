#pragma once

#include "CoreMinimal.h"
#include "../Item.h"
#include "WeaponType.h"
#include "Weapon.generated.h"

/** Custom log category for the Weapon class. */
DECLARE_LOG_CATEGORY_EXTERN(LogWeapon, Log, All);

/**
 * A weapon item that can be picked up, equipped, and dropped by characters.
 * Uses a box trace (WeaponBoxTraceStart → WeaponBoxTraceEnd) for hit detection
 * during attack animations. Applies damage and dispatches GetHit events to
 * actors implementing IHitInterface.
 */
UCLASS()
class SOULCOLLECTOR_API AWeapon : public AItem
{
	GENERATED_BODY()

public:
	AWeapon();

	void Tick(float DeltaTime) override;

	/** Attaches the weapon to the character, calls EquipWeapon, plays pickup sound. */
	void Take(class ABaseCharacter* BaseCharacter) override;

	/** Detaches the weapon from the character and re-enables its hover state. */
	void Drop(class ABaseCharacter* BaseCharacter) override;

	/** Attaches the weapon mesh to the given socket on the owner's skeletal mesh. */
	void AttachToSocket(const FName& SocketName);

	/** Enables or disables the weapon box collision used for hit detection. */
	void EnableWeaponCollision(const bool bEnable);

	FORCEINLINE EWeaponType GetType() const { return WeaponType; }

protected:
	void BeginPlay() override;

	/** Cached skeletal mesh of the owning character — used for attach/detach. */
	TObjectPtr<USkeletalMeshComponent> AttachmentOwner;

	/** Determines whether this is a one-handed or two-handed weapon. */
	UPROPERTY(EditDefaultsOnly, Category = Settings)
	EWeaponType WeaponType{ EWeaponType::EWT_OneHanded };

#pragma region WeaponSphere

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

#pragma endregion WeaponSphere

#pragma region WeaponBox

	/** Box component that triggers hit detection during attack animations. */
	UPROPERTY(EditDefaultsOnly, Category = Settings)
	TObjectPtr<UBoxComponent> WeaponBox;

	/** Start point of the box trace sweep (set in Blueprint per weapon asset). */
	UPROPERTY(VisibleAnywhere, Category = "Box Trace")
	TObjectPtr<USceneComponent> WeaponBoxTraceStart;

	/** End point of the box trace sweep. */
	UPROPERTY(VisibleAnywhere, Category = "Box Trace")
	TObjectPtr<USceneComponent> WeaponBoxTraceEnd;

	/** Returns true if the overlapped actor is the weapon's own owner. */
	bool OverlappedItself(AActor* OtherActor) const;

	/** Returns true if an enemy weapon hit another enemy — prevents friendly fire. */
	bool EnemyHitEnemy(AActor* OtherActor) const;

	/** Returns true if the hit actor is alive (or is not a character at all). */
	bool HitAliveCharacter(AActor* OtherActor) const;

	UFUNCTION()
	void OnWeaponBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                              AActor* OtherActor,
	                              UPrimitiveComponent* OtherComp,
	                              int32 OtherBodyIndex,
	                              bool bFromSweep,
	                              const FHitResult& SweepResult);

	UFUNCTION()
	void OnWeaponBoxEndOverlap(UPrimitiveComponent* OverlappedComponent,
	                            AActor* OtherActor,
	                            UPrimitiveComponent* OtherComp,
	                            int32 OtherBodyIndex);

	/** Runs the box trace and returns the first hit result. */
	FHitResult GetWeaponBoxTrace();

	/** Tracks actors already hit in this swing to prevent double-hits. */
	TArray<AActor*> ActorsToIgnoreInBoxTrace;

	/** Half-extents of the box trace in cm. */
	UPROPERTY(EditAnywhere, Category = "Properties")
	FVector BoxTraceExtent{ 2.5f, 2.5f, 2.5f };

#pragma endregion WeaponBox

#pragma region Fields

	/** Blueprint event raised at the impact point — used to trigger field system effects. */
	UFUNCTION(BlueprintImplementableEvent)
	void CreateFields(const FVector& Location);

#pragma endregion Fields

#pragma region Damage

	/** Base damage applied per successful hit. */
	UPROPERTY(EditAnywhere, Category = "Properties")
	float Damage{ 20.0f };

#pragma endregion Damage
};
