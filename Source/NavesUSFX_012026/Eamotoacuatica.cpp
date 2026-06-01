// ============================================================
//  EAMotoAcuatica.cpp
// ============================================================
#include "EAMotoAcuatica.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEAMotoAcuatica::AEAMotoAcuatica()
{
    VelocidadMovimiento = 650.f;
    TiempoVida = 12.f;
    Tonelaje = 0.5f;
    NivelAgua = 0.f;
}

void AEAMotoAcuatica::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.6f, 1.2f, 0.5f));
    }
    UE_LOG(LogTemp, Log, TEXT("EAMotoAcuatica [%s] → malla configurada."), *GetName());
}