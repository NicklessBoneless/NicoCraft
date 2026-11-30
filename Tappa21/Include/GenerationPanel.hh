#ifndef GENERATION_PANEL_HH
#define GENERATION_PANEL_HH

#include <imgui.h>
#include "TerrainConfig.hh"

namespace fcg{
    //Pannello ImGui per scegliere algoritmo, seed e parametri fBm (fractional brownian motion) e rigenerare il mondo
    class GenerationPanel{
    public:
        enum class Action{ None, Regenerate };

    private:
        TerrainConfig config;
        double lastGenerationMs = -1.0;

    public:
        explicit GenerationPanel(const TerrainConfig& initialConfig) : config(initialConfig){}

        const TerrainConfig& GetConfig() const{
            return config;
        }

        void SetLastGenerationMs(double milliseconds){
            lastGenerationMs = milliseconds;
        }

        //Va chiamata tra ImGui::SFML::Update() e ImGui::Render()
        Action Draw(){
            Action result = Action::None;

            //Il menu di pausa occupa tutta la finestra: senza il focus forzato potrebbe coprire il pannello
            ImGui::SetNextWindowPos(ImVec2(20.0f, 20.0f), ImGuiCond_FirstUseEver);
            ImGui::SetNextWindowSize(ImVec2(380.0f, 0.0f), ImGuiCond_FirstUseEver);
            ImGui::Begin("Generazione terreno", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

            int type = (int) config.noiseType;
            if(ImGui::BeginCombo("Algoritmo", NoiseTypeName(config.noiseType))){
                for(int i = 0; i < noiseTypeCount; i++){
                    bool selected = (i == type);
                    if(ImGui::Selectable(NoiseTypeName((NoiseType) i), selected)){
                        config.noiseType = (NoiseType) i;
                    }
                }
                ImGui::EndCombo();
            }

            int seed = (int) config.seed;
            if(ImGui::InputInt("Seed", &seed)){
                config.seed = seed < 0 ? 0u : (uint32_t) seed;
            }

            ImGui::SliderInt("Octaves", &config.fractal.octaves, 1, 8);
            ImGui::SliderFloat("HeightAmplitude", &config.heightAmplitude, 1.f, 100.f, "%.2f");
            ImGui::SliderFloat("Frequency", &config.fractal.frequency, 0.005f, 0.1f, "%.3f");
            ImGui::SliderFloat("Lacunarity", &config.fractal.frequencyMultiplier, 1.5f, 3.5f, "%.2f");
            ImGui::SliderFloat("Persistence", &config.fractal.amplitudeMultiplier, 0.1f, 0.9f, "%.2f");

            ImGui::Separator();
            ImGui::Checkbox("Caverne", &config.caves.enabled);

            if(config.caves.enabled){
                ImGui::Checkbox("Sponge (spugna)", &config.caves.spongeEnabled);
                if(config.caves.spongeEnabled){
                    ImGui::SliderInt("Sponge octaves", &config.caves.spongeFractal.octaves, 1, 6);
                    ImGui::SliderFloat("Sponge frequency", &config.caves.spongeFractal.frequency, 0.01f, 0.15f, "%.3f");
                    ImGui::SliderFloat("Sponge lacunarity", &config.caves.spongeFractal.frequencyMultiplier, 1.5f, 3.5f, "%.2f");
                    ImGui::SliderFloat("Sponge persistence", &config.caves.spongeFractal.amplitudeMultiplier, 0.1f, 0.9f, "%.2f");
                    ImGui::SliderFloat("Sponge size (Threshold)", &config.caves.spongeThreshold, 0.05f, 0.7f, "%.2f");
                    ImGui::SliderFloat("Horizontal sponge scale", &config.caves.spongeHorizontalScale, 0.5f, 3.0f, "%.2f");
                    ImGui::SliderFloat("Depth bias", &config.caves.depthBias, 0.0f, 0.5f, "%.2f");
                }

                ImGui::Checkbox("Tunnel 3D (worm3D)", &config.caves.worms3DEnabled);
                if(config.caves.worms3DEnabled){
                    ImGui::SliderInt("Worm octaves", &config.caves.worm3DFractal.octaves, 1, 6);
                    ImGui::SliderFloat("Worm frequency", &config.caves.worm3DFractal.frequency, 0.001f, 0.08f, "%.3f");
                    ImGui::SliderFloat("Worm lacunarity", &config.caves.worm3DFractal.frequencyMultiplier, 1.0f, 3.5f, "%.2f");
                    ImGui::SliderFloat("Worm persistence", &config.caves.worm3DFractal.amplitudeMultiplier, 0.001f, 0.7f, "%.2f");
                    ImGui::SliderFloat("Density tunnel", &config.caves.worm3DCaveDensity, 0.1f, 1.0f, "%.2f");
                    ImGui::SliderFloat("Tunnel thickness (Threshold)", &config.caves.worm3DThreshold, 0.001f, 0.08f, "%.3f");
                    ImGui::SliderFloat("Horizontal tunnel scale", &config.caves.worm3DHorizontalScale, 0.5f, 3.0f, "%.2f");
                    ImGui::SliderInt("Min Tunnel Height", &config.caves.worm3DMinCeilingHeight, 0, 10, "%d");
                }

                ImGui::Checkbox("Tunnel 2D (worm2D)", &config.caves.worm2DEnabled);
                if(config.caves.worm2DEnabled){
                    ImGui::SliderInt("Worm2D path octaves", &config.caves.worm2DPathFractal.octaves, 1, 8);
                    ImGui::SliderFloat("Worm2D path frequency", &config.caves.worm2DPathFractal.frequency, 0.003f, 0.05f, "%.3f");
                    ImGui::SliderFloat("Worm2D path persistence", &config.caves.worm2DPathFractal.amplitudeMultiplier, 0.1f, 0.7f, "%.2f");
                    ImGui::SliderFloat("Worm2D path thickness (Threshold)", &config.caves.worm2DThreshold, 0.005f, 0.1f, "%.3f");
                    ImGui::SliderFloat("Worm2D Density", &config.caves.worm2DDensity,0.01f,1.0f,"%.2f");
                    ImGui::SliderFloat("Elevation frequency", &config.caves.worm2DElevationFractal.frequency, 0.002f, 0.03f, "%.3f");
                    ImGui::SliderInt("Max tunnel Height", &config.caves.worm2DCenterMaxTunnelHeight, 2, 10);
                    ImGui::SliderInt("Worm2D min Height", &config.caves.worm2DMinY, 3, 120);
                    ImGui::SliderInt("Worm2D max Height", &config.caves.worm2DMaxY, 3, 200);
                }

                ImGui::SliderInt("Margine superficie (surface)", &config.caves.surfaceMargin, 0, 12);
            }            

            if(ImGui::Button("Rigenera")){
                result = Action::Regenerate;
            }

            if(lastGenerationMs >= 0.0){
                ImGui::Text("Ultima generazione: %.0f ms", lastGenerationMs);
            }

            ImGui::End();
            return result;
        }
    };
}

#endif
