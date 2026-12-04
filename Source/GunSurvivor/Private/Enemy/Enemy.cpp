// Hungg ne


#include "Enemy/Enemy.h"

#include "PaperZDAnimInstance.h"
#include "Character/Hero/Hero.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (Hero == nullptr)
	{
		Hero = Cast<AHero>(UGameplayStatics::GetActorOfClass(this, HeroClass));
	}
	
	bIsAlive = true;
	
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OverlapBegin);
}

void AEnemy::FollowTarget()
{
	if (bIsAlive)
	{
		FVector HeroLocation = Hero->GetActorLocation();
		FVector CurrentLocation = GetActorLocation();
		FVector DistanceToMove = HeroLocation - CurrentLocation;
		float DistanceToMoveLength = DistanceToMove.Size();
		if (DistanceToMoveLength >= StopDistance)
		{
			DistanceToMove.Normalize();
			UpdateDirection(DistanceToMove.X);
			FVector NewLocation = CurrentLocation + (DistanceToMove * Speed * GetWorld()->GetDeltaSeconds());
			SetActorLocation(NewLocation);
		}
	}
}

void AEnemy::UpdateDirection(float MoveDirection)
{
	FRotator CurrentRotation = GetActorRotation();
	
	if (MoveDirection >= 0.f)
	{
		if (CurrentRotation.Yaw != 0.f)
		{
			SetActorRotation(FRotator(CurrentRotation.Pitch, 0.f, CurrentRotation.Roll));
		}
	}
	else
	{
		if (CurrentRotation.Yaw != 180.f)
		{
			SetActorRotation(FRotator(CurrentRotation.Pitch, 180.f, CurrentRotation.Roll));
		}
	}
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (Hero != nullptr)
	{
		if (Hero->IsStillAlive())
		{
			FollowTarget();
		}
		else Hero == nullptr;
	}
}

void AEnemy::Die()
{
	bIsAlive = false;
	GetAnimInstance()->JumpToNode(FName("JumpDie"), FName("EnemyStateMachine"));
}

void AEnemy::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                          int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (bIsAlive && OtherActor == Hero && Hero->IsStillAlive())
	{
		UE_LOG(LogTemp, Log, TEXT("OtherActor: %s"), *OtherActor->GetName());
		Hero->TakeDamage();
	}
	
}
