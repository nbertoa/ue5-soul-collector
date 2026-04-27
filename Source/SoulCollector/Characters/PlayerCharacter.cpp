#include "PlayerCharacter.h"

#include "../Components/AttributeComponent.h"
#include "../HUD/PlayerHUD.h"
#include "../HUD/PlayerOverlay.h"
#include "../Items/Item.h"
#include "../Items/Weapons/Weapon.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GroomComponent.h"

DEFINE_LOG_CATEGORY(LogPlayerCharacter);

#pragma region Overrides

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->bUsePawnControlRotation = true;

	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraBoom);

	Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = TEXT("head");

	Eyebrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	Eyebrows->SetupAttachment(GetMesh());
	Eyebrows->AttachmentName = TEXT("head");

	UCharacterMovementComponent* CharMovement = GetCharacterMovement();
	check(CharMovement);
	CharMovement->bOrientRotationToMovement = true;
	CharMovement->RotationRate = FRotator(0.0f, 400.0f, 0.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Allow the mesh to receive weapon box overlap events.
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,
	                                         ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic,
	                                         ECollisionResponse::ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	InitPlayerOverlay();
}

#pragma region Attack

bool APlayerCharacter::CanAttack() const
{
	return
		IsAlive() &&
		IsEquipped() &&
		IsUnoccupied() &&
		IsOnHitReaction() == false;
}

void APlayerCharacter::Attack()
{
	Super::Attack();

	if (CanAttack())
	{
		PlayAttackMontage();
		ActionState = EActionState::EAS_Attacking;
	}
}

void APlayerCharacter::EndAttack()
{
	Super::EndAttack();

	if (IsAlive())
	{
		ActionState = EActionState::EAS_Unoccupied;
	}
}

#pragma endregion Attack

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TryToRecoverStamina(DeltaTime);
	TryToRecoverHealth(DeltaTime);
	UpdatePlayerOverlay();
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	check(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ThisClass::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"),   this, &ThisClass::MoveRight);
	PlayerInputComponent->BindAxis(TEXT("Turn"),        this, &ThisClass::Turn);
	PlayerInputComponent->BindAxis(TEXT("LookUp"),      this, &ThisClass::LookUp);

	PlayerInputComponent->BindAction(TEXT("Jump"),   IE_Pressed, this, &ThisClass::Jump);
	PlayerInputComponent->BindAction(TEXT("Equip"),  IE_Pressed, this, &ThisClass::EKeyPressed);
	PlayerInputComponent->BindAction(TEXT("Drop"),   IE_Pressed, this, &ThisClass::DropEquippedWeapon);
	PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &ThisClass::Attack);
	PlayerInputComponent->BindAction(TEXT("Dodge"),  IE_Pressed, this, &ThisClass::Dodge);
}

#pragma endregion Overrides

float APlayerCharacter::TakeDamage(float DamageAmount,
                                   const FDamageEvent& DamageEvent,
                                   AController* EventInstigator,
                                   AActor* DamageCauser)
{
	// Dodge frames: all incoming damage is ignored while dodging.
	if (IsDodging())
	{
		return 0;
	}

	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (Attributes->IsAlive())
	{
		EndAttack();
		OnAttackAnimationEnd();
	}
	else
	{
		Die();
	}

	return DamageAmount;
}

#pragma region Movement

bool APlayerCharacter::CanJump() const
{
	return
		IsAlive() &&
		IsUnoccupied() &&
		IsPlayingAttackAnimation() == false;
}

void APlayerCharacter::Jump()
{
	if (CanJump())
	{
		Super::Jump();
	}
}

void APlayerCharacter::GetHit_Implementation(const FVector& ImpactLocation, AActor* Hitter)
{
	if (IsDodging())
	{
		return;
	}

	Super::GetHit_Implementation(ImpactLocation, Hitter);

	if (IsAlive())
	{
		ActionState = EActionState::EAS_HitReaction;
	}
}

bool APlayerCharacter::CanWalk() const
{
	return
		IsAlive() &&
		IsPlayingAttackAnimation() == false &&
		IsAttacking() == false &&
		IsUnoccupied();
}

FRotationMatrix APlayerCharacter::GetYawControlRotationMatrix() const
{
	const FRotator ControlRotation = GetControlRotation();
	const FRotator YawControlRotation(0.0f, ControlRotation.Yaw, 0.0f);
	return FRotationMatrix(YawControlRotation);
}

void APlayerCharacter::MoveForward(const float Value)
{
	if (Value != 0.0f && CanWalk())
	{
		const FVector YawForward = GetYawControlRotationMatrix().GetUnitAxis(EAxis::X);
		AddMovementInput(YawForward, Value);
	}
}

void APlayerCharacter::Turn(const float Value)
{
	AddControllerYawInput(Value);
}

void APlayerCharacter::LookUp(const float Value)
{
	AddControllerPitchInput(Value);
}

void APlayerCharacter::MoveRight(const float Value)
{
	if (Value != 0.0f && CanWalk())
	{
		const FVector YawRight = GetYawControlRotationMatrix().GetUnitAxis(EAxis::Y);
		AddMovementInput(YawRight, Value);
	}
}

#pragma endregion Movement

#pragma region Items

void APlayerCharacter::SetOverlappingItem(AItem* Item)
{
	check(Item);
	OverlappingItem = Item;
}

void APlayerCharacter::ClearOverlappingItem(AItem* Item)
{
	check(Item);
	if (OverlappingItem == Item)
	{
		OverlappingItem = nullptr;
	}
}

void APlayerCharacter::TakeOverlappingItem()
{
	check(OverlappingItem);
	check(OverlappingItem->IsTaken() == false);
	OverlappingItem->Take(this);
	OverlappingItem = nullptr;
}

bool APlayerCharacter::CanTakeOrEquipItem() const
{
	return
		IsAlive() &&
		IsUnoccupied() &&
		IsPlayingAttackAnimation() == false &&
		GetCharacterMovement()->IsFalling() == false;
}

void APlayerCharacter::EKeyPressed()
{
	if (CanTakeOrEquipItem() == false)
	{
		return;
	}

	if (OverlappingItem)
	{
		TakeOverlappingItem();
	}
	else if (IsValid(CurrentWeapon))
	{
		ActionState = EActionState::EAS_Equipping;

		if (IsEquipped())
		{
			PlayUnequipMontage();
		}
		else
		{
			PlayEquipMontage();
		}
	}
}

#pragma endregion Items

#pragma region States

void APlayerCharacter::PrintActionState()
{
	switch (ActionState)
	{
	case EActionState::EAS_Dead:         UE_LOG(LogPlayerCharacter, Log, TEXT("Dead"));         break;
	case EActionState::EAS_Attacking:    UE_LOG(LogPlayerCharacter, Log, TEXT("Attacking"));    break;
	case EActionState::EAS_Equipping:    UE_LOG(LogPlayerCharacter, Log, TEXT("Equipping"));    break;
	case EActionState::EAS_HitReaction:  UE_LOG(LogPlayerCharacter, Log, TEXT("HitReaction"));  break;
	case EActionState::EAS_Unoccupied:   UE_LOG(LogPlayerCharacter, Log, TEXT("Unoccupied"));   break;
	default: break;
	}
}

#pragma endregion States

#pragma region Items

void APlayerCharacter::EquipWeapon(AWeapon* Weapon)
{
	Super::EquipWeapon(Weapon);
	UpdateCharacterStateByEquippedWeaponType();
}

void APlayerCharacter::AddSoul()
{
	check(Attributes);
	Attributes->ReceiveSoul();
}

void APlayerCharacter::AddGold(const int32 Count)
{
	check(Attributes);
	Attributes->ReceiveGold(Count);
}

#pragma endregion Items

#pragma region Death

void APlayerCharacter::Die()
{
	Super::Die();
	ActionState = EActionState::EAS_Dead;
}

#pragma endregion Death

void APlayerCharacter::UpdateCharacterStateByEquippedWeaponType()
{
	check(CurrentWeapon);

	switch (CurrentWeapon->GetType())
	{
	case EWeaponType::EWT_OneHanded:
		CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
		break;
	case EWeaponType::EWT_TwoHanded:
		CharacterState = ECharacterState::ECS_EquippedTwoHandedWeapon;
		break;
	default:
		CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
		break;
	}
}

bool APlayerCharacter::CanDropEquippedWeapon() const
{
	return
		IsAlive() &&
		IsEquipped() &&
		IsUnoccupied() &&
		IsPlayingAttackAnimation() == false &&
		GetCharacterMovement()->IsFalling() == false;
}

void APlayerCharacter::DropEquippedWeapon()
{
	if (CanDropEquippedWeapon() == false)
	{
		return;
	}

	check(CurrentWeapon);
	CurrentWeapon->Drop(this);
	CurrentWeapon = nullptr;
	CharacterState = ECharacterState::ECS_Unequipped;
}

void APlayerCharacter::OnEquip()
{
	check(IsEquipped() == false);
	check(CurrentWeapon);

	CurrentWeapon->AttachToSocket(GetWeaponSocketName());
	UpdateCharacterStateByEquippedWeaponType();
}

void APlayerCharacter::OnUnequip()
{
	check(IsEquipped());
	check(CurrentWeapon);

	CurrentWeapon->AttachToSocket(GetSpineSocketName());
	CharacterState = ECharacterState::ECS_Unequipped;
}

void APlayerCharacter::OnEquippingFinished()
{
	ActionState = EActionState::EAS_Unoccupied;
}

void APlayerCharacter::PlayEquipMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(EquipMontage);

	AnimInstance->Montage_Play(EquipMontage);
	AnimInstance->Montage_JumpToSection(TEXT("Equip"), EquipMontage);
}

void APlayerCharacter::PlayUnequipMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(EquipMontage);

	AnimInstance->Montage_Play(EquipMontage);
	AnimInstance->Montage_JumpToSection(TEXT("Unequip"), EquipMontage);
}

void APlayerCharacter::HitReactEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
}

#pragma endregion Equip

#pragma region HUD

void APlayerCharacter::InitPlayerOverlay()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	check(PlayerController);

	APlayerHUD* PlayerHUD = Cast<APlayerHUD>(PlayerController->GetHUD());
	check(PlayerHUD);

	PlayerOverlay = PlayerHUD->GetPlayerOverlay();
	check(PlayerOverlay);

	check(Attributes);
	PlayerOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
	PlayerOverlay->SetStaminaBarPercent(1.0f);
	PlayerOverlay->SetGoldCount(0);
	PlayerOverlay->SetSoulCount(0);
}

void APlayerCharacter::UpdatePlayerOverlay()
{
	check(PlayerOverlay);
	check(Attributes);

	PlayerOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
	PlayerOverlay->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	PlayerOverlay->SetGoldCount(Attributes->GetGoldCount());
	PlayerOverlay->SetSoulCount(Attributes->GetSoulCount());
}

#pragma endregion HUD

#pragma region Dodge

bool APlayerCharacter::IsDodging() const
{
	return ActionState == EActionState::EAS_Dodging;
}

bool APlayerCharacter::CanDodge() const
{
	check(Attributes);

	return
		Attributes->GetStamina() >= DodgeStaminaConsumption &&
		IsAlive() &&
		IsUnoccupied() &&
		GetCharacterMovement()->IsFalling() == false;
}

void APlayerCharacter::Dodge()
{
	if (CanDodge() == false)
	{
		return;
	}

	check(Attributes);
	Attributes->DecrementStamina(DodgeStaminaConsumption);
	PlayDodgeMontage();
	ActionState = EActionState::EAS_Dodging;
}

void APlayerCharacter::PlayDodgeMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(DodgeMontage);

	AnimInstance->Montage_Play(DodgeMontage);
}

void APlayerCharacter::TryToRecoverStamina(const float DeltaTime)
{
	if (IsUnoccupied() == false)
	{
		return;
	}

	check(Attributes);
	Attributes->RecoverStamina(StaminaRecoveryRate * DeltaTime);
}

void APlayerCharacter::DodgingEnded()
{
	ActionState = EActionState::EAS_Unoccupied;
}

#pragma endregion Dodge

#pragma region Health

void APlayerCharacter::TryToRecoverHealth(const float DeltaTime)
{
	if (IsUnoccupied() == false)
	{
		return;
	}

	check(Attributes);
	Attributes->RecoverHealth(HealthRecoveryRate * DeltaTime);
}

#pragma endregion Health
