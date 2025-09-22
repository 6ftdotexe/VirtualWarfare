#include "PlayerCharacter.h"
#include "Weapons/WeaponBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "Net/UnrealNetwork.h"

APlayerCharacter::APlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    MaxHealth = 100.f;
    Health = MaxHealth;

    UCameraComponent* CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    CameraComp->SetupAttachment(GetCapsuleComponent());
    CameraComp->SetRelativeLocation(FVector(0, 0, 64));
    CameraComp->bUsePawnControlRotation = true;
}

void APlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    if (HasAuthority())
    {
        // server can spawn weapon; or let client spawn only for visuals
    }
    SpawnAndAttachDefaultWeapon();
}

void APlayerCharacter::SpawnAndAttachDefaultWeapon()
{
    if (!DefaultWeaponClass || CurrentWeapon) return;

    FActorSpawnParameters Params;
    Params.Owner = this;
    Params.Instigator = GetInstigator();

    CurrentWeapon = GetWorld()->SpawnActor<AWeaponBase>(DefaultWeaponClass, Params);
    if (CurrentWeapon)
    {
        // Attach to mesh socket if you have one; fallback to root
        USceneComponent* AttachComp = GetMesh() ? GetMesh() : GetRootComponent();
        CurrentWeapon->AttachToComponent(AttachComp, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None);
        CurrentWeapon->Initialize(this);
    }
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("MoveForward", this, &APlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight",  this, &APlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis("Turn",       this, &APlayerCharacter::Turn);
    PlayerInputComponent->BindAxis("LookUp",     this, &APlayerCharacter::LookUp);
    PlayerInputComponent->BindAction("Jump",   IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction("Fire",   IE_Pressed, this, &APlayerCharacter::InputFirePressed);
    PlayerInputComponent->BindAction("Reload", IE_Pressed, this, &APlayerCharacter::InputReload);
}

void APlayerCharacter::MoveForward(float V){ if (Controller && V!=0.f) AddMovementInput(GetActorForwardVector(), V); }
void APlayerCharacter::MoveRight(float V) { if (Controller && V!=0.f) AddMovementInput(GetActorRightVector(),  V); }
void APlayerCharacter::Turn(float R)      { AddControllerYawInput(R); }
void APlayerCharacter::LookUp(float R)    { AddControllerPitchInput(R); }

void APlayerCharacter::InputFirePressed()
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;
    FVector CamLoc; FRotator CamRot; PC->GetPlayerViewPoint(CamLoc, CamRot);
    Server_RequestFire(CamLoc, CamRot.Vector());
}

void APlayerCharacter::InputReload()
{
    Server_RequestReload();
}

void APlayerCharacter::Server_RequestFire_Implementation(const FVector& CamLoc, const FVector& CamForward)
{
    if (CurrentWeapon) CurrentWeapon->ServerFire(CamLoc, CamForward);
}

void APlayerCharacter::Server_RequestReload_Implementation()
{
    if (CurrentWeapon) CurrentWeapon->ServerReload();
}

int32 APlayerCharacter::GetAmmoInClip() const
{
    return CurrentWeapon ? CurrentWeapon->AmmoInClip : 0;
}

void APlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(APlayerCharacter, Health);
    DOREPLIFETIME(APlayerCharacter, CurrentWeapon);
}
