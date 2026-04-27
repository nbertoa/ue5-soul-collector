#pragma once

#include "CoreMinimal.h"
#include "../Characters/BaseCharacter.h"
#include "EnemyState.h"
#include "PatrolMode.h"
#include "Enemy.generated.h"

/** Custom log category for the Enemy class. */
DECLARE_LOG_CATEGORY_EXTERN(LogEnemy, Log, All);

/**
 * AI-controlled enemy character.
 * Patrols between waypoints using AAIController and PawnSensing.
 * Transitions between Patrolling → Chasing → Attacking → Engaging states.
 * Spawns a weapon on BeginPlay and drops a soul on death.
 * Uses MotionWarping to warp toward the combat target during attacks.
 */
UCLASS()
class SOULCOLLECTOR_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemy();

	void Tick(float DeltaTime) override;

	void GetHit_Implementation(const FVector& ImpactLocation,
	                           AActor* Hitter) override;

	float TakeDamage(float DamageAmount,
	                 const FDamageEvent& DamageEvent,
	                 class AController* EventInstigator,
	                 AActor* DamageCauser) override;

	virtual void Destroyed() override;

protected:
	void BeginPlay() override;

#pragma region Attack

	void Attack() override;

	FTimerHandle AttackTimer;

	void StartAttackTimer();
	void ClearAttackTimer();

	void OnAttackAnimationEnd() override;

	/** Minimum delay in seconds between consecutive attack attempts. */
	UPROPERTY(EditAnywhere, Category = Attack)
	float AttackMinDelayTime{ 0.5f };

	/** Maximum delay in seconds between consecutive attack attempts. */
	UPROPERTY(EditAnywhere, Category = Attack)
	float AttackMaxDelayTime{ 1.0f };

#pragma endregion Attack

#pragma region State

	UPROPERTY(BlueprintReadOnly)
	EEnemyState EnemyState{ EEnemyState::EES_Patrolling };

	bool IsTargetOutsideCombatRadius() const;
	bool IsTargetInsideAttackRadius() const;

	bool IsPatrolling() const;
	void Patrol();
	bool ShouldPatrol() const;

	bool IsChasing() const;
	void Chase();
	bool ShouldChase() const;

	bool IsAttacking() const;
	void AttackTarget();
	bool CanAttack() const override;

	bool IsEngaging() const;

	bool IsDead() const;
	void Die() override;

#pragma endregion State

private:

#pragma region Utils

	bool IsInTargetRange(AActor* Target, const double Radius) const;

	/** Prints the current EnemyState to the screen — for debugging only. */
	void PrintState() const;

#pragma endregion Utils

#pragma region Health

	void ShowHealthBar();
	void HideHealthBar();
	void UpdateHealthBar();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UHealthBarComponent> HealthBar;

#pragma endregion Health

#pragma region Combat

	bool IsCombatTargetDead() const;

	void UpdateCombatTarget();

	void ChaseTarget();

	/** The actor currently being pursued or attacked. Null when patrolling. */
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<AActor> CombatTarget;

	/** Distance at which the enemy re-enters patrol mode (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Combat,
	          meta = (AllowPrivateAccess = "true"))
	double CombatRadius{ 500.f };

	/** Distance at which the enemy begins attacking instead of chasing (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Combat,
	          meta = (AllowPrivateAccess = "true"))
	double AttackRadius{ 150.f };

	UPROPERTY(EditAnywhere, Category = States)
	double ChasingSpeed{ 300.f };

#pragma endregion Combat

#pragma region Navigation

	void InitAI();
	void UpdatePatrolling();
	void SetPatrolTimer();
	bool ReachedPatrolTarget() const;
	void MoveToCurrentPatrolTarget();
	void UpdatePatrolTargetIndex();
	void UpdateLoopPatrolTargetIndex();
	void UpdateBackAndForthPatrolTargetIndex();
	AActor* GetCurrentPatrolTarget() const;

	TObjectPtr<AAIController> AIController;

	int32 CurrentPatrolTargetIndex{ 0 };

	/** Loop: wraps around at the end. BackAndForth: reverses direction at each end. */
	UPROPERTY(EditInstanceOnly, Category = "AI Navigation")
	EPatrolMode PatrolMode{ EPatrolMode::EPM_Loop };

	/** Sign (+1/-1) tracking direction of travel for BackAndForth patrol mode. */
	int32 BackAndForthIndexOffset{ 1 };

	/** Ordered list of patrol waypoint actors placed in the level. Min 2 if non-empty. */
	UPROPERTY(EditInstanceOnly, Category = "AI Navigation")
	TArray<TObjectPtr<AActor>> PatrolTargets;

	/** Radius in cm within which the enemy considers a patrol waypoint reached. */
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	double PatrolRadius{ 200.f };

	FTimerHandle PatrolTimer;

	void ClearPatrolTimer();

	/** Seconds the enemy waits at each patrol waypoint before moving to the next. */
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float WaitTimeBetweenPatrolPoints{ 3.0f };

	/** MoveRequest acceptance radius when chasing the player (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI Navigation",
	          meta = (AllowPrivateAccess = "true"))
	float ChaseAcceptanceRadius{ 50.0f };

	/** MoveRequest acceptance radius for patrol waypoint moves (cm). */
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	float PatrolAcceptanceRadius{ 15.0f };

	UPROPERTY(EditAnywhere, Category = "States")
	float PatrollingSpeed{ 125.0f };

#pragma endregion Navigation

#pragma region PawnSensing

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UPawnSensingComponent> PawnSensing;

	UFUNCTION()
	void PawnSeen(APawn* SeenPawn);

#pragma endregion PawnSensing

#pragma region Weapon

	void SpawnWeapon();

	TObjectPtr<AWeapon> CurrentWeapon;

	/** Blueprint subclass of AWeapon spawned on BeginPlay. */
	UPROPERTY(EditAnywhere)
	TSubclassOf<class AWeapon> WeaponClass;

#pragma endregion Weapon

#pragma region MotionWarping

	FVector GetTranslationWarpTarget() const;
	FVector GetRotationWarpTarget() const;
	void UpdateMotionWarping();

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UMotionWarpingComponent> MotionWarping;

	/** Distance offset from the combat target used for the translation warp (cm). */
	UPROPERTY(EditAnywhere, Category = "Motion Warping")
	double WarpTargetDistance{ 75.0f };

#pragma endregion MotionWarping

#pragma region Items

	void SpawnSoul();

	/** Blueprint subclass of ASoul spawned above the enemy's location on death. */
	UPROPERTY(EditAnywhere, Category = Items)
	TSubclassOf<class ASoul> SoulClass;

#pragma endregion Items
};
