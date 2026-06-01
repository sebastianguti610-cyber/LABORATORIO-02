// ============================================================
//  EnemigoAcuatico.cpp
// ============================================================
#include "EnemigoAcuatico.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoAcuatico::AEnemigoAcuatico()
{
    VelocidadMovimiento = 300.f;
    TiempoVida = 30.f;
}

void AEnemigoAcuatico::BeginPlay()
{
    FVector Pos = GetActorLocation();
    Pos.Z = NivelAgua;
    SetActorLocation(Pos);

    LimiteMin.Z = NivelAgua;
    LimiteMax.Z = NivelAgua;

    Super::BeginPlay();

    UE_LOG(LogTemp, Log,
        TEXT("AEnemigoAcuatico [%s] → nivel agua=%.0f tonelaje=%.0f"),
        *GetName(), NivelAgua, Tonelaje);
}

void AEnemigoAcuatico::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cylinder.Shape_Cylinder'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
}