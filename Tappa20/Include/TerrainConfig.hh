#ifndef TERRAIN_CONFIG_HH
#define TERRAIN_CONFIG_HH

#include <cstdint>
#include <memory>

#include "Noise.hh"
#include "PerlinNoise.hh"

namespace fcg{
    enum class NoiseType{ Perlin = 0 };

    constexpr int noiseTypeCount = 1;
    
    inline const char* NoiseTypeName(NoiseType type){
        switch(type){
            case NoiseType::Perlin: return "Perlin";
            default: return "Perlin";
        }
    }

    inline std::unique_ptr<Noise> CreateNoise(NoiseType type, uint32_t seed){
        switch(type){
            default: return std::make_unique<PerlinNoise>(seed);
        }
    }

    struct CavesConfig{
        bool enabled = true;

        int minY = 2; //Sotto questa quota non si scava mai
        int surfaceMargin = 0; //Strati intatti sotto la superficie (0 = ingressi visibili)

        //Spugne: si scava dove il rumore supera la soglia (piu' bassa = piu' vuoto)
        bool spongeEnabled = !true;
        FractalParams spongeFractal = {3, 0.020f, 2.00f, 0.45f}; //oct.,freq.,lacun.,persist.
        float spongeThreshold = 0.32f;
        float spongeHorizontalScale = 1.30f; //> 1 schiaccia la spugna in verticale (larghe e più basse)
        float depthBias = 0.03f; //Di quanto sale la soglia vicino alla superficie (0 = nessun effetto)

        //Tunnel 3D (worm3D): si scava dove due campi sono entrambi vicini a zero
        bool worms3DEnabled = !true;
        FractalParams worm3DFractal = {3, 0.012f, 2.0f, 0.35f}; //oct.,freq.,lacun.,persist.
        float worm3DThreshold = 0.030f; //Piu' alta = tunnel piu' larghi
        float worm3DHorizontalScale = 2.05f;
        float worm3DCaveDensity = 0.45f; //Frazione di tunnel rispetto ai valori base: scala insieme frequenza e soglia
        int worm3DMinCeilingHeight = 3;
        
        //Tunnel 2D (worm2D): 
        //- Il percorso viene generato da un campo 2D (si scava quando è vicino a zero).
        //- La quota del tunnel è generata da un secondo campo 2D. L'altezza max un parametro diretto
        bool worm2DEnabled = true;
        FractalParams worm2DPathFractal = {5, 0.015f, 1.55f, 0.7f}; //oct.,freq.,lacun.,persist.
        FractalParams worm2DElevationFractal = {4, 0.008f, 2.1f, 0.6f}; //oct.,freq.,lacun.,persist.
        float worm2DDensity = 0.50f;
        float worm2DThreshold = 0.055f; //Larghezza del tunnel in pianta
        int worm2DCenterMaxTunnelHeight = 5; //Altezza massima della sezione (blocchi)
        int worm2DMinY = minY;           //Quota minima del centro del tunnel
        int worm2DMaxY = 70;          //Quota massima del centro del tunnel
    };

    //Dati usati per la generazione del mondo, rende i mondi replicabili
    struct TerrainConfig{
        NoiseType noiseType = NoiseType::Perlin;
        CavesConfig caves;
        uint32_t seed = 8008;
        FractalParams fractal;
        float heightAmplitude = 30.0f;
    };
}

#endif
