// ============================================================
//  EALancha.cpp
// ============================================================
#include "EALancha.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEALancha::AEALancha()
{
    VelocidadMovimiento = 500.f;
    TiempoVida = 18.f;
    Tonelaje = 5.f;
    NivelAgua = 0.f;
}

void AEALancha::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Wedge_A.Shape_Wedge_A'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
    UE_LOG(LogTemp, Log, TEXT("EALancha [%s] → malla configurada."), *GetName());
}