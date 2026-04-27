#include "Enemy.h"

#include "../Characters/PlayerCharacter.h"
#include "../Components/AttributeComponent.h"
#include "../HUD/HealthBarComponent.h"
#include "../Items/Soul.h"
#include "../Items/Weapons/Weapon.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "MotionWarpingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "TimerManager.h"

DEFINE_LOG_CATEGORY(LogEnemy);

#pragma region Overrides

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	UCapsuleComponent* Capsule = GetCapsuleComponent();
	check(Capsule);
	Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,
	                                       ECollisionResponse::ECR_Ignore);

	USkeletalMeshComponent* SkMesh = GetMesh();
	check(SkMesh);
	SkMesh->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	SkMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,
	                                      ECollisionResponse::ECR_Block);
	SkMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,
	                                      ECollisionResponse::ECR_Ignore);
	SkMesh->SetGenerateOverlapEvents(true);

	HealthBar = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
	PawnSensing->SightRadius = 4000.f;
	PawnSensing->SetPeripheralVisionAngle(45.0f);

	MotionWarping = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarping"));
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();

	InitAI();
	HideHealthBar();
	SpawnWeapon();

	if (IsPatrolling())
	{
		MoveToCurrentPatrolTarget();
	}
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateHealthBar();

	if (IsDead())
	{
		return;
	}

	if (IsPatrolling() == false)
	{
		UpdateCombatTarget();
	}
	else
	{
		UpdatePatrolling();
	}

	UpdateMotionWarping();
}

void AEnemy::GetHit_Implementation(const FVector& ImpactLocation,
                                   AActor* Hitter)
{
	Super::GetHit_Implementation(ImpactLocation, Hitter);

	if (IsAlive())
	{
		ShowHealthBar();
	}

	ClearPatrolTimer();
	ClearAttackTimer();
}

float AEnemy::TakeDamage(float DamageAmount,
                         const FDamageEvent& DamageEvent,
                         AController* EventInstigator,
                         AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (Attributes->IsAlive() == false)
	{
		Die();
	}
	else
	{
		check(EventInstigator);
		CombatTarget = EventInstigator->GetPawn();

		if (IsPatrolling())
		{
			Chase();
		}
		else if (IsEngaging())
		{
			EndAttack();
			OnAttackAnimationEnd();
		}
	}

	return DamageAmount;
}

void AEnemy::Destroyed()
{
	if (IsValid(CurrentWeapon))
	{
		CurrentWeapon->Destroy();
	}
}

#pragma endregion Overrides

#pragma region Attack

void AEnemy::Attack()
{
	Super::Attack();

	EnemyState = EEnemyState::EES_Engaging;
	PlayAttackMontage();
}

void AEnemy::StartAttackTimer()
{
	const float AttackTime = FMath::RandRange(AttackMinDelayTime, AttackMaxDelayTime);
	GetWorldTimerManager().SetTimer(AttackTimer, this, &ThisClass::Attack, AttackTime);
}

void AEnemy::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}

void AEnemy::OnAttackAnimationEnd()
{
	Super::OnAttackAnimationEnd();

	if (IsPatrolling() == false)
	{
		EnemyState = EEnemyState::EES_EngagingEnded;
	}
}

#pragma endregion Attack

#pragma region State

bool AEnemy::IsTargetOutsideCombatRadius() const
{
	check(CombatTarget);
	return IsInTargetRange(CombatTarget.Get(), CombatRadius);
}

bool AEnemy::IsTargetInsideAttackRadius() const
{
	check(CombatTarget);
	return IsInTargetRange(CombatTarget.Get(), AttackRadius);
}

bool AEnemy::IsPatrolling() const
{
	return EnemyState == EEnemyState::EES_Patrolling;
}

void AEnemy::Patrol()
{
	EnemyState = EEnemyState::EES_Patrolling;
	CombatTarget = nullptr;
	ClearAttackTimer();
	GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;
	HideHealthBar();
	MoveToCurrentPatrolTarget();
}

bool AEnemy::ShouldPatrol() const
{
	return
		IsCombatTargetDead() ||
		(IsTargetOutsideCombatRadius() == false && IsEngaging() == false);
}

bool AEnemy::IsChasing() const
{
	return EnemyState == EEnemyState::EES_Chasing;
}

void AEnemy::Chase()
{
	check(IsChasing() == false);
	EnemyState = EEnemyState::EES_Chasing;
	ClearPatrolTimer();
	ClearAttackTimer();
	GetCharacterMovement()->MaxWalkSpeed = ChasingSpeed;
	ChaseTarget();
}

bool AEnemy::ShouldChase() const
{
	return
		IsTargetInsideAttackRadius() == false &&
		IsChasing() == false &&
		IsEngaging() == false;
}

bool AEnemy::IsAttacking() const
{
	return EnemyState == EEnemyState::EES_Attacking;
}

void AEnemy::AttackTarget()
{
	check(IsAttacking() == false);
	EnemyState = EEnemyState::EES_Attacking;
	StartAttackTimer();
}

bool AEnemy::CanAttack() const
{
	return
		IsTargetInsideAttackRadius() &&
		IsEngaging() == false &&
		IsAttacking() == false;
}

bool AEnemy::IsEngaging() const
{
	return EnemyState == EEnemyState::EES_Engaging;
}

bool AEnemy::IsDead() const
{
	return EnemyState == EEnemyState::EES_Dead;
}

void AEnemy::Die()
{
	Super::Die();

	EnemyState = EEnemyState::EES_Dead;
	ClearAttackTimer();
	ClearPatrolTimer();
	HideHealthBar();
	GetCharacterMovement()->bOrientRotationToMovement = false;
	EndAttack();
	SpawnSoul();
	SetLifeSpan(5.0f);

	UE_LOG(LogEnemy, Log, TEXT("%s: Died"), *GetName());
}

#pragma endregion State

#pragma region Utils

bool AEnemy::IsInTargetRange(AActor* Target, const double Radius) const
{
	check(Target);
	const double DistanceToTarget = (Target->GetActorLocation() - GetActorLocation()).Size();
	return DistanceToTarget <= Radius;
}

void AEnemy::PrintState() const
{
	switch (EnemyState)
	{
	case EEnemyState::EES_Dead:          UE_LOG(LogEnemy, Log, TEXT("%s: Dead"), *GetName());          break;
	case EEnemyState::EES_Attacking:     UE_LOG(LogEnemy, Log, TEXT("%s: Attacking"), *GetName());     break;
	case EEnemyState::EES_Chasing:       UE_LOG(LogEnemy, Log, TEXT("%s: Chasing"), *GetName());       break;
	case EEnemyState::EES_Engaging:      UE_LOG(LogEnemy, Log, TEXT("%s: Engaging"), *GetName());      break;
	case EEnemyState::EES_EngagingEnded: UE_LOG(LogEnemy, Log, TEXT("%s: EngagingEnded"), *GetName()); break;
	case EEnemyState::EES_Patrolling:    UE_LOG(LogEnemy, Log, TEXT("%s: Patrolling"), *GetName());    break;
	default:                             UE_LOG(LogEnemy, Warning, TEXT("%s: Unknown state"), *GetName()); break;
	}
}

#pragma endregion Utils

#pragma region Health

void AEnemy::ShowHealthBar()
{
	check(HealthBar);
	HealthBar->SetVisibility(true);
}

void AEnemy::HideHealthBar()
{
	check(HealthBar);
	HealthBar->SetVisibility(false);
}

void AEnemy::UpdateHealthBar()
{
	check(HealthBar);
	check(Attributes);
	HealthBar->SetPercent(Attributes->GetHealthPercent());
}

#pragma endregion Health

#pragma region Combat

bool AEnemy::IsCombatTargetDead() const
{
	check(CombatTarget);
	ABaseCharacter* BaseCharacter = Cast<ABaseCharacter>(CombatTarget.Get());
	check(BaseCharacter);
	return BaseCharacter->IsAlive() == false;
}

void AEnemy::UpdateCombatTarget()
{
	check(IsPatrolling() == false);
	check(IsDead() == false);

	if (CombatTarget == nullptr)
	{
		return;
	}

	if (ShouldPatrol())
	{
		Patrol();
	}
	else if (ShouldChase())
	{
		Chase();
	}
	else if (CanAttack())
	{
		AttackTarget();
	}
}

void AEnemy::ChaseTarget()
{
	check(CombatTarget);
	check(AIController);

	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(CombatTarget.Get());
	MoveRequest.SetAcceptanceRadius(ChaseAcceptanceRadius);
	AIController->MoveTo(MoveRequest);
}

#pragma endregion Combat

#pragma region Navigation

void AEnemy::InitAI()
{
	AIController = Cast<AAIController>(GetController());
	check(AIController);
	check(PatrolTargets.IsEmpty() || PatrolTargets.Num() >= 2);

	check(PawnSensing);
	PawnSensing->OnSeePawn.AddDynamic(this, &ThisClass::PawnSeen);

	GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;
}

void AEnemy::UpdatePatrolling()
{
	check(IsDead() == false);
	check(PatrolTargets.IsEmpty() || PatrolTargets.Num() >= 2);

	if (PatrolTargets.IsEmpty())
	{
		return;
	}

	if (ReachedPatrolTarget())
	{
		UpdatePatrolTargetIndex();
		SetPatrolTimer();
	}
}

void AEnemy::SetPatrolTimer()
{
	GetWorldTimerManager().SetTimer(PatrolTimer, this,
	                                &ThisClass::MoveToCurrentPatrolTarget,
	                                WaitTimeBetweenPatrolPoints);
}

bool AEnemy::ReachedPatrolTarget() const
{
	return IsInTargetRange(GetCurrentPatrolTarget(), PatrolRadius);
}

void AEnemy::MoveToCurrentPatrolTarget()
{
	check(AIController);

	if (PatrolTargets.IsEmpty())
	{
		return;
	}

	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(GetCurrentPatrolTarget());
	MoveRequest.SetAcceptanceRadius(PatrolAcceptanceRadius);
	AIController->MoveTo(MoveRequest);
}

void AEnemy::UpdatePatrolTargetIndex()
{
	if (PatrolMode == EPatrolMode::EPM_Loop)
	{
		UpdateLoopPatrolTargetIndex();
	}
	else
	{
		UpdateBackAndForthPatrolTargetIndex();
	}
}

void AEnemy::UpdateLoopPatrolTargetIndex()
{
	check(PatrolMode == EPatrolMode::EPM_Loop);

	CurrentPatrolTargetIndex = CurrentPatrolTargetIndex + 1;
	if (CurrentPatrolTargetIndex == PatrolTargets.Num())
	{
		CurrentPatrolTargetIndex = 0;
	}
}

void AEnemy::UpdateBackAndForthPatrolTargetIndex()
{
	check(PatrolMode == EPatrolMode::EPM_BackAndForth);

	CurrentPatrolTargetIndex = CurrentPatrolTargetIndex + BackAndForthIndexOffset;
	if (CurrentPatrolTargetIndex == -1)
	{
		// Reached the start — reverse direction and skip the first waypoint.
		CurrentPatrolTargetIndex = 1;
		BackAndForthIndexOffset *= -1;
	}
	else if (CurrentPatrolTargetIndex == PatrolTargets.Num())
	{
		// Reached the end — reverse direction and step back one.
		CurrentPatrolTargetIndex = PatrolTargets.Num() - 2;
		BackAndForthIndexOffset *= -1;
	}
}

AActor* AEnemy::GetCurrentPatrolTarget() const
{
	check(CurrentPatrolTargetIndex < PatrolTargets.Num());
	return PatrolTargets[CurrentPatrolTargetIndex].Get();
}

void AEnemy::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
}

#pragma endregion Navigation

#pragma region PawnSensing

void AEnemy::PawnSeen(APawn* SeenPawn)
{
	check(SeenPawn);

	if (IsDead() || IsChasing() || Cast<APlayerCharacter>(SeenPawn) == nullptr)
	{
		return;
	}

	CombatTarget = SeenPawn;

	if (IsAttacking() == false && IsEngaging() == false)
	{
		Chase();
	}
}

#pragma endregion PawnSensing

#pragma region Weapon

void AEnemy::SpawnWeapon()
{
	check(WeaponClass);
	check(CurrentWeapon == nullptr);

	UWorld* World = GetWorld();
	check(World);

	CurrentWeapon = World->SpawnActor<AWeapon>(WeaponClass);
	CurrentWeapon->Take(this);

	UE_LOG(LogEnemy, Log, TEXT("%s: Weapon spawned"), *GetName());
}

#pragma endregion Weapon

#pragma region MotionWarping

FVector AEnemy::GetTranslationWarpTarget() const
{
	check(CombatTarget);

	const FVector TargetLocation = CombatTarget->GetActorLocation();
	const FVector ThisLocation = GetActorLocation();

	FVector TargetToThis = (ThisLocation - TargetLocation).GetSafeNormal();
	TargetToThis *= WarpTargetDistance;

	return TargetLocation + TargetToThis;
}

FVector AEnemy::GetRotationWarpTarget() const
{
	check(CombatTarget);
	return CombatTarget->GetActorLocation();
}

void AEnemy::UpdateMotionWarping()
{
	if (CombatTarget == nullptr)
	{
		return;
	}

	check(MotionWarping);
	MotionWarping->AddOrUpdateWarpTargetFromLocation(
		FName("TranslationWarpingTarget"), GetTranslationWarpTarget());
	MotionWarping->AddOrUpdateWarpTargetFromLocation(
		FName("RotationWarpingTarget"), GetRotationWarpTarget());
}

#pragma endregion MotionWarping

#pragma region Items

void AEnemy::SpawnSoul()
{
	UWorld* World = GetWorld();
	check(World);
	check(SoulClass);

	const FVector SpawnLocation = GetActorLocation() + FVector(0.0f, 0.0f, 125.0f);
	ASoul* SpawnedSoul = World->SpawnActor<ASoul>(SoulClass, SpawnLocation, GetActorRotation());
	check(SpawnedSoul);
	SpawnedSoul->SetOwner(this);
}

#pragma endregion Items
