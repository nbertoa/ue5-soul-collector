#pragma once

#include "CoreMinimal.h"
#include "../Enemy/DeathPose.h"
#include "../Interfaces/HitInterface.h"
#include "GameFramework/Character.h"
#include "BaseCharacter.generated.h"

/** Custom log category for the BaseCharacter class. */
DECLARE_LOG_CATEGORY_EXTERN(LogBaseCharacter, Log, All);

/**
 * Abstract base class for all playable and AI characters.
 * Manages the AttributeComponent, weapon equip/drop, attack/death montages,
 * directional hit reactions, and the IHitInterface implementation.
 */
UCLASS()
class SOULCOLLECTOR_API ABaseCharacter : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();

	void Tick(float DeltaTime) override;

	bool IsAlive() const;

#pragma region Weapon

	virtual FName GetWeaponSocketName() const;

	virtual void EquipWeapon(class AWeapon* Weapon);

#pragma endregion Weapon

#pragma region Hit

	void GetHit_Implementation(const FVector& ImpactLocation,
	                           AActor* Hitter) override;

	float TakeDamage(float DamageAmount,
	                 const FDamageEvent& DamageEvent,
	                 class AController* EventInstigator,
	                 AActor* DamageCauser) override;

#pragma endregion Hit

	FORCEINLINE EDeathPose GetDeathPose() const { return DeathPose; }

protected:
	void BeginPlay() override;

#pragma region Attributes

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAttributeComponent> Attributes;

#pragma endregion Attributes

#pragma region Attack

	virtual bool CanAttack() const;
	virtual void Attack();

	UFUNCTION(BlueprintCallable)
	virtual void StartAttack();

	UFUNCTION(BlueprintCallable)
	virtual void EndAttack();

	UFUNCTION(BlueprintCallable)
	virtual void OnAttackAnimationStart();

	UFUNCTION(BlueprintCallable)
	virtual void OnAttackAnimationEnd();

	bool IsPlayingAttackAnimation() const;

	void PlayAttackMontage();
	void StopAttackMontage();

	/** Attack animation montage — sections are chosen randomly per swing. */
	UPROPERTY(EditDefaultsOnly, Category = Attack)
	TObjectPtr<UAnimMontage> AttackMontage;

	/** Playback rate multiplier for the attack montage. */
	UPROPERTY(EditDefaultsOnly, Category = Attack)
	float AttackRate{ 1.0f };

#pragma endregion Attack

#pragma region Death

	void PlayDeathMontage();
	FName GetRandomDeathMontageSection();
	virtual void Die();

	UPROPERTY(EditDefaultsOnly, Category = Health)
	TObjectPtr<UAnimMontage> DeathMontage;

	int32 DeathMontageSectionCount{ 0 };

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	EDeathPose DeathPose;

#pragma endregion Death

#pragma region Weapon

	TObjectPtr<AWeapon> CurrentWeapon;

	bool bPlayingAttackAnimation{ false };

#pragma endregion Weapon

#pragma region Utils

	/** Counts valid sections in an AnimMontage and stores the result. */
	void InitMontageSectionCount(class UAnimMontage* AnimMontage, int32& SectionCount);

#pragma endregion Utils

#pragma region Hit

	void PlayHitReactMontage(const FName& SectionName);

	/**
	 * Determines the hit reaction section name (Front/Back/Left/Right)
	 * based on the angle between the actor's forward vector and the impact direction.
	 */
	FName GetHitReactSectionName(const FVector& ImpactLocation) const;

	UPROPERTY(EditDefaultsOnly, Category = Hit)
	TObjectPtr<UAnimMontage> HitReactMontage;

	void PlayHitSound(const FVector& Location);

	UPROPERTY(EditDefaultsOnly, Category = Hit)
	TObjectPtr<USoundBase> HitSound;

	void SpawnHitParticles(const FVector& Location);

	UPROPERTY(EditDefaultsOnly, Category = Hit)
	TObjectPtr<UParticleSystem> HitParticles;

#pragma endregion Hit

private:

#pragma region Attack

	/** Returns a random section name from the attack montage. */
	FName GetRandomAttackMontageSection() const;

	int32 AttackMontageSectionCount{ 0 };

#pragma endregion Attack
};
