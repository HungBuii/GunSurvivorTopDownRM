// Hungg ne


#include "Character/Hero/Hero.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PaperSpriteComponent.h"
#include "PaperZDAnimInstance.h"
#include "Bullet/Bullet.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Player/GunSurvivorPlayerController.h"

AHero::AHero()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	
	GunParent = CreateDefaultSubobject<USceneComponent>(TEXT("GunParent"));
	GunParent->SetupAttachment(RootComponent);
	
	GunSprite = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("GunSprite"));
	GunSprite->SetupAttachment(GunParent);
	
	BulletSpawnPosition = CreateDefaultSubobject<USceneComponent>(TEXT("BulletSpawnPosition"));
	BulletSpawnPosition->SetupAttachment(GunSprite);
}

void AHero::BeginPlay()
{
	Super::BeginPlay();
	
	AGunSurvivorPlayerController* GunSurvivorPlayerController = Cast<AGunSurvivorPlayerController>(Controller);
	if (GunSurvivorPlayerController)
	{
		
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>
														(GunSurvivorPlayerController->GetLocalPlayer());

		if (Subsystem)
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
	
	CurrentSpeed = Speed;
	bIsAlive = true;
}

void AHero::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AHero::Move);
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Completed, this, &AHero::MoveCompleted);
		
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AHero::Fire);
	}
}

void AHero::Move(const FInputActionValue& Value)
{
	FVector2D MoveActionValue = Value.Get<FVector2D>();
	GEngine->AddOnScreenDebugMessage(1, 10.f, FColor::White, MoveActionValue.ToString());
	CurrentMoveValue = MoveActionValue;
	
	if (bIsAlive)
	{
		if (abs(MoveActionValue.Y) > 0)
		{
			FVector CurrentLocation = GetActorLocation();
		
			if ( (CurrentLocation.Z >= LimitValueMovement && MoveActionValue.Y > 0.f) || 
				(CurrentLocation.Z <= -LimitValueMovement && MoveActionValue.Y < 0.f) )
			{
				CurrentSpeed = 0.f;
			}
			else CurrentSpeed = Speed;
		
			FVector DistanceToMove = GetActorUpVector() * CurrentSpeed * MoveActionValue.Y * GetWorld()->GetDeltaSeconds();
			FVector NewLocation = CurrentLocation + DistanceToMove;
			SetActorLocation(NewLocation);
		}
	
		if (abs(MoveActionValue.X) > 0)
		{
			UpdateDirection(MoveActionValue.X);
		
			FVector CurrentLocation = GetActorLocation();
		
			if ( (CurrentLocation.X >= LimitValueMovement && MoveActionValue.X > 0.f) || 
				(CurrentLocation.X <= -LimitValueMovement && MoveActionValue.X < 0.f) )
			{
				CurrentSpeed = 0.f;
			}
			else CurrentSpeed = Speed;
		
			FVector DistanceToMove = GetActorForwardVector() * CurrentSpeed * GetWorld()->GetDeltaSeconds();
			FVector NewLocation = CurrentLocation + DistanceToMove;
			SetActorLocation(NewLocation);
		}
	}
}

void AHero::MoveCompleted()
{
	CurrentMoveValue = FVector2D::ZeroVector;
}

void AHero::Fire()
{
	if (bIsAlive)
	{
		ABullet* Bullet = GetWorld()->SpawnActor<ABullet>(BulletActorToSpawn, BulletSpawnPosition->GetComponentLocation(),
			FRotator::ZeroRotator);
		check(Bullet);
	
		// Get mouse world location
		AGunSurvivorPlayerController* GunSurvivorPlayerController = Cast<AGunSurvivorPlayerController>(Controller);
		check(GunSurvivorPlayerController);
		FVector MouseWorldLocation, MouseWorldDirection;
		GunSurvivorPlayerController->DeprojectMousePositionToWorld(MouseWorldLocation, MouseWorldDirection);
	
		// Calculate bullet direction
		FVector CurrentLocation = GetActorLocation();
		FVector2D BulletLocation = FVector2D(MouseWorldLocation.X - CurrentLocation.X,
			MouseWorldLocation.Z - CurrentLocation.Z);
		BulletLocation.Normalize(); // BulletLocation length = 1, direction keep (normalize)
	
		// Bullet fired
		Bullet->Launch(BulletLocation);
	}
}

void AHero::UpdateDirection(float MoveDirection)
{
	AGunSurvivorPlayerController* GunSurvivorPlayerController = Cast<AGunSurvivorPlayerController>(Controller);
	FRotator CurrentRotation = GunSurvivorPlayerController->GetControlRotation();
	
	if (MoveDirection > 0.f)
	{
		if (CurrentRotation.Yaw != 0.f)
		{
			GunSurvivorPlayerController->SetControlRotation(FRotator(CurrentRotation.Pitch, 0.f, CurrentRotation.Roll));
		}
	}
	
	if (MoveDirection < 0.f)
	{
		if (CurrentRotation.Yaw != 180.f)
		{
			GunSurvivorPlayerController->SetControlRotation(FRotator(CurrentRotation.Pitch, 180.f, CurrentRotation.Roll));
		}
	}
}

void AHero::RotateGunDirection()
{
	AGunSurvivorPlayerController* GunSurvivorPlayerController = Cast<AGunSurvivorPlayerController>(Controller);
	
	if (GunSurvivorPlayerController)
	{
		FVector MouseWorldLocation, MouseWorldDirection;
		GunSurvivorPlayerController->DeprojectMousePositionToWorld(MouseWorldLocation, MouseWorldDirection);
		
		FVector CurrentLocation = GetActorLocation();
		FVector Start = FVector(CurrentLocation.X, 0.f, CurrentLocation.Z);
		FVector Target = FVector(MouseWorldLocation.X, 0.f, MouseWorldLocation.Z);
		FRotator GunParentRotator = UKismetMathLibrary::FindLookAtRotation(Start, Target);
		
		GunParent->SetWorldRotation(GunParentRotator);
	}
}

float AHero::GetHP()
{
	return HP;
}

void AHero::SetHP(float NewHP)
{
}

void AHero::TakeDamage()
{
	if (bIsAlive)
	{
		HP -= 1;
	
		if (HP <= 0)
		{
			HP = 0;
			bIsAlive = false;
			Died();
		}
	}
}

void AHero::Died()
{
	GetAnimInstance()->JumpToNode(FName("JumpDie"), FName("HeroStateMachine"));
}

void AHero::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bIsAlive)
	{
		// Rotate the gun
		RotateGunDirection();
	}
}

FVector2D AHero::GetCurrentMoveValue() const
{
	return CurrentMoveValue;
}
