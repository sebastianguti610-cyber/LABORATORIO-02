// ============================================================
//  ETBlindado.h  –  Enemigo Terrestre: Blindado (APC)
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoTerrestre.h"
#include "ETBlindado.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AETBlindado : public AEnemigoTerrestre
{
    GENERATED_BODY()

public:
    AETBlindado();

    /** ¿Tiene torreta giratoria? */
    UPROPERTY(Category = "Blindado", EditAnywhere, BlueprintReadWrite)
    bool bTieneTorreta = true;

    /** Nivel de protección STANAG (1-6) */
    UPROPERTY(Category = "Blindado", EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "1", ClampMax = "6"))
    int32 NivelProteccionSTANAG = 4;

protected:
    virtual void ConfigurarMalla() override;
};