#pragma once

#include "CoreMinimal.h"
#include "../Items/Weapons/WeaponType.h"
#include "ActionState.h"
#include "BaseCharacter.h"
#include "CharacterState.h"
#include "PlayerCharacter.generated.h"

/** Custom log category for the PlayerCharacter class. */
DECLARE_LOG_CATEGORY_EXTERN(LogPlayerCharacter, Log, All);

/**
 * The player-controlled character.
 * Handles input, equip/unequip montages, dodge with stamina consumption,
 * passive health and stamina recovery, and HUD overlay updates.
 */
UCLASS()
class SOULCOLLECTOR_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	void Tick(float DeltaTime) override;
	void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

#pragma region Items

	void SetOverlappingItem(class AItem* Item);
	void ClearOverlappingItem(class AItem* Item);

	void EquipWeapon(class AWeapon* Weapon) override;

	void AddSoul();
	void AddGold(const int32 Count);

#pragma endregion Items

	FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }
	FORCEINLINE EActionState GetActionState() const { return ActionState; }

	bool CanJump() const;
	void Jump() override;

	void GetHit_Implementation(const FVector& ImpactLocation,
	                           AActor* Hitter) override;

	float TakeDamage(float DamageAmount,
	                 const FDamageEvent& DamageEvent,
	                 class AController* EventInstigator,
	                 AActor* DamageCauser) override;

protected:
	void BeginPlay() override;

#pragma region Attack

	bool CanAttack() const override;
	void Attack() override;
	void EndAttack() override;

#pragma endregion Attack

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> ViewCamera;

#pragma region Movement

	bool CanWalk() const;
	FRotationMatrix GetYawControlRotationMatrix() const;
	void MoveForward(const float Value);
	void Turn(const float Value);
	void LookUp(const float Value);
	void MoveRight(const float Value);

#pragma endregion Movement

#pragma region Hair

	UPROPERTY(VisibleAnywhere, Category = Hair)
	TObjectPtr<UGroomComponent> Hair;

	UPROPERTY(VisibleAnywhere, Category = Hair)
	TObjectPtr<UGroomComponent> Eyebrows;

#pragma endregion Hair

#pragma region Items

	void TakeOverlappingItem();

	/** Item currently within the player's pickup sphere — null when out of range. */
	TObjectPtr<AItem> OverlappingItem;

	bool CanTakeOrEquipItem() const;
	void EKeyPressed();

#pragma endregion Items

#pragma region States

	ECharacterState CharacterState{ ECharacterState::ECS_Unequipped };

	void PrintActionState();

	EActionState ActionState{ EActionState::EAS_Unoccupied };

#pragma endregion States

#pragma region Attack

	FORCEINLINE bool IsAttacking() const { return ActionState == EActionState::EAS_Attacking; }
	FORCEINLINE bool IsUnoccupied() const { return ActionState == EActionState::EAS_Unoccupied; }

#pragma endregion Attack

#pragma region Death

	void Die() override;

#pragma endregion Death

#pragma region Equip

	FORCEINLINE FName GetSpineSocketName() { return TEXT("SpineSocket"); }

	void UpdateCharacterStateByEquippedWeaponType();

	bool CanDropEquippedWeapon() const;
	void DropEquippedWeapon();

	UFUNCTION(BlueprintCallable)
	void OnEquip();

	UFUNCTION(BlueprintCallable)
	void OnUnequip();

	UFUNCTION(BlueprintCallable)
	void OnEquippingFinished();

	FORCEINLINE bool IsEquipped() const { return CharacterState != ECharacterState::ECS_Unequipped; }

	void PlayEquipMontage();
	void PlayUnequipMontage();

	UPROPERTY(EditDefaultsOnly, Category = Equip)
	TObjectPtr<UAnimMontage> EquipMontage;

#pragma endregion Equip

#pragma region Hit

	FORCEINLINE bool IsOnHitReaction() const { return ActionState == EActionState::EAS_HitReaction; }

	UFUNCTION(BlueprintCallable)
	void HitReactEnd();

#pragma endregion Hit

#pragma region HUD

	void InitPlayerOverlay();
	void UpdatePlayerOverlay();

	TObjectPtr<UPlayerOverlay> PlayerOverlay;

#pragma endregion HUD

#pragma region Dodge

	bool IsDodging() const;
	bool CanDodge() const;
	void Dodge();
	void PlayDodgeMontage();
	void TryToRecoverStamina(const float DeltaTime);

	UFUNCTION(BlueprintCallable)
	void DodgingEnded();

	UPROPERTY(EditDefaultsOnly, Category = Dodge)
	TObjectPtr<UAnimMontage> DodgeMontage;

	float DodgeStaminaConsumption{ 20.0f };

	/** Stamina units recovered per second while the player is unoccupied. */
	UPROPERTY(EditAnywhere, Category = Dodge)
	float StaminaRecoveryRate{ 10.0f };

#pragma endregion Dodge

#pragma region Health

	void TryToRecoverHealth(const float DeltaTime);

	/** Health units recovered per second while the player is unoccupied. */
	UPROPERTY(EditAnywhere, Category = Health)
	float HealthRecoveryRate{ 1.0f };

#pragma endregion Health
};
