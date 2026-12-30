// The module's side of link.h: keeps the analysis going while a page is open, and sends it the spectrum
#include "plugin/PluginSpectralAnalyzer.hpp"
#include "link.h"
#include "plugin.h"

#include <mutex>
#include <vector>

namespace {
class SpectrumPage : public wclap_dpf::PageExtension {
public:
    explicit SpectrumPage(PluginSpectralAnalyzer &plugin) : fPlugin(plugin) {}

    void opened(const Send &) override
    {
        fFrequencies.clear();
        fSentCount = 0;
    }

    void update(const Send &send) override
    {
        fPlugin.setEditorIsVisible();

        {
            const std::lock_guard<SpinMutex> lock(fPlugin.fSendMutex);
            if (fSentCount == fPlugin.fSendCount)
                return;
            fSentCount = fPlugin.fSendCount;
            const uint32_t size = fPlugin.fSendSize;
            const float *frequencies = fPlugin.fSendFrequencies.data();
            const float *magnitudes = fPlugin.fSendMagnitudes.data();
            fNewFrequencies.assign(frequencies, frequencies + size);
            fMagnitudes.assign(magnitudes, magnitudes + DISTRHO_PLUGIN_NUM_INPUTS * size);
        }

        if (fFrequencies != fNewFrequencies) {
            fFrequencies = fNewFrequencies;
            send(kFrameFrequencies, fFrequencies.data(), fFrequencies.size() * sizeof(float));
        }
        send(kFrameMagnitudes, fMagnitudes.data(), fMagnitudes.size() * sizeof(float));
    }

private:
    PluginSpectralAnalyzer &fPlugin;
    std::vector<float> fFrequencies, fNewFrequencies, fMagnitudes;
    uint32_t fSentCount = 0;
};
} // namespace

std::unique_ptr<wclap_dpf::PageExtension> wclap_dpf::createPageExtension(DISTRHO_NAMESPACE::Plugin &plugin)
{
    return std::make_unique<SpectrumPage>(static_cast<PluginSpectralAnalyzer &>(plugin));
}
