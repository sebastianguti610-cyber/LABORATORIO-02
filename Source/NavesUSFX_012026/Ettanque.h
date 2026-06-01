// ============================================================
//  ETTanque.h  –  Enemigo Terrestre: Tanque
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETTanque.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AETTanque : public AEnemigoTerrestre
{
    GENERATED_BODY()

public:
    AETTanque();

    /** Calibre del cañón principal (mm) */
    UPROPERTY(Category = "Tanque", EditAnywhere, BlueprintReadWrite)
    float CalibreCanon = 120.f;

    /** Grosor del blindaje frontal (mm) */
    UPROPERTY(Category = "Tanque", EditAnywhere, BlueprintReadWrite)
    float GrosurBlindaje = 300.f;

protected:
    virtual void ConfigurarMalla() override;
};