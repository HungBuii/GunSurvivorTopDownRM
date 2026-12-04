// Hungg ne


#include "Bullet/Bullet.h"

#include "PaperSpriteComponent.h"
#include "Components/SphereComponent.h"
#include "Enemy/Enemy.h"

// Sets default values
ABullet::ABullet()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	SetRootComponent(SphereComp);

	BulletSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("BulletSprite"));
	BulletSprite->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();
	
	SphereComp->OnComponentBeginOverlap.AddDynamic(this, &ABullet::OverlapBegin);
}

void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Bullet movement when fired
	FVector CurrentLocation = GetActorLocation();
	FVector2D DistaneToMove = Direction * Speed * GetWorld()->GetDeltaSeconds();
	FVector NewLocation = CurrentLocation + FVector(DistaneToMove.X, 0.f, DistaneToMove.Y);
	SetActorLocation(NewLocation);
}

void ABullet::Launch(FVector2D BulletDirection)
{
	Direction = BulletDirection;
	
	GetWorldTimerManager().SetTimer(DestroyBulletTimerHandle, this, &ABullet::OnWaitTimerTimeoutToDestroy,
				1.f, false, TimerCount);
	
}

void ABullet::OnWaitTimerTimeoutToDestroy()
{
	Destroy();
}

void ABullet::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	AEnemy* Enemy = Cast<AEnemy>(OtherActor);

	if (Enemy && Enemy->IsStillAlive())
	{
		DisableBullet();
		// Enemy->Die();
	}
}

void ABullet::DisableBullet()
{
	if (bIsDisable) return;

	bIsDisable = true;

	SphereComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	BulletSprite->DestroyComponent();
}

