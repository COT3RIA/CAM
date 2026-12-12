#pragma once

#include "PluginProcessor.h"
#include "Looks.h"
#include "Themes.h"
#include "Recorder.h"
#include "Strings.h"
#include <juce_video/juce_video.h>

#include <array>

class WebcamAudioProcessorEditor : public juce::AudioProcessorEditor,
                                   private juce::CameraDevice::Listener,
                                   private juce::Timer
{
public:
    explicit WebcamAudioProcessorEditor (WebcamAudioProcessor&);
    ~WebcamAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // Полупрозрачная панель, которая лежит поверх видео
    struct OverlayPanel : public juce::Component
    {
        explicit OverlayPanel (ThemeLook& l) : theme (l) {}

        void paint (juce::Graphics& g) override
        {
            const auto b = getLocalBounds().toFloat();

            // Векторные темы рисуют свою полупрозрачную панель. PNG-темы рассчитаны на узкую вертикальную панель,
            // для горизонтальной полосы поверх видео у них остаётся тёмная полупрозрачная подложка.
            if (theme.isSoft())
            {
                theme.drawPanel (g, b, 0.82f, 12.0f);
                return;
            }

            g.setColour (juce::Colour (0x73000000));
            g.fillRoundedRectangle (b, 10.0f);
            g.setColour (juce::Colour (0x1fffffff));
            g.drawRoundedRectangle (b.reduced (0.5f), 10.0f, 1.0f);
        }

        ThemeLook& theme;
    };

    // Как именно идёт текущая запись
    enum class RecordKind
    {
        none,
        nativeVideo,        // видео пишет сама камера (WMV/MOV), без звука
        nativeVideoAndWav,  // видео пишет камера, звук отдельным WAV-файлом
        avi                 // один AVI-файл: видео и звук вместе
    };

    // CameraDevice::Listener (вызывается из потока камеры)
    void imageReceived (const juce::Image& image) override;

    // Timer (сообщение-поток)
    void timerCallback() override;

    void openCamera (int deviceIndex);
    void cameraOpened (std::unique_ptr<juce::CameraDevice> device, const juce::String& error);
    void closeCamera();
    void toggleRecording();
    void startRecording (bool byTransport = false);
    void stopRecordingInternal();
    void refreshDisplay();
    void pollTransport();
    juce::File getRecordingsFolder() const;
    void chooseRecordingsFolder();
    juce::Image applyLook (const juce::Image& source);
    void reapplyLook();
    void updateLevels();
    void showIndicatorsMenu();
    bool isMeterPillShown() const;
    juce::Rectangle<int> getMeterPillBounds() const;
    void drawMeterPill (juce::Graphics&, float alpha);
    void drawWave (juce::Graphics&, float alpha);
    void drawRecPill (juce::Graphics&);
    AudioSettings makeAudioSettings() const;
    juce::String resolveProjectName() const;
    juce::String makeUniqueBaseName (const juce::File& folder) const;

    void setStatus (loc::Text id, const juce::String& arg = {});
    juce::String getStatusText() const;
    juce::String tr (loc::Text text) const { return loc::get (proc.language, text); }

    void styleControls();
    void applyThemeColours();
    void populateMicBox();
    void applyLanguage();
    void updateControlsEnabled();
    juce::String getEffectiveMicName() const;

    void updateOverlay();
    void adaptToVideoAspect (int videoWidth, int videoHeight);
    juce::Rectangle<int> getStatusBounds() const;
    juce::Rectangle<int> getRecBounds() const;

    WebcamAudioProcessor& proc;

    std::unique_ptr<juce::CameraDevice> camera;
    int openGeneration = 0;

    juce::StringArray cameraNames, micNames;

    ThemeLook look;   // объявлен раньше всех компонентов: удаляется после них
    OverlayPanel topBar { look };
    juce::ComboBox cameraBox, lensBox, lookBox, audioBox, micBox, modeBox, themeBox;
    juce::ToggleButton mirrorButton, vignetteButton, grainButton, syncButton;
    juce::TextButton recordButton, folderButton, chooseFolderButton, langButton, indicatorsButton;
    juce::Label offsetLabel;
    juce::Slider offsetSlider;
    juce::TextEditor projectEdit;

    loc::Text statusId = loc::Text::none;
    juce::String statusArg;
    juce::uint32 statusExpireMs = 0;   // когда временное сообщение должно исчезнуть (0 = не исчезает)
    juce::String videoSizeText;
    float overlayAlpha = 1.0f;
    juce::uint32 showUntilMs = 0;

    juce::CriticalSection frameLock;
    juce::Image latestFrame;
    bool newFrame = false;

    juce::Image rawFrame;      // кадр камеры как есть
    juce::Image currentFrame;  // после цветового фильтра: его видно в окне и пишет AVI
    juce::uint32 lookFrameCounter = 0;
    juce::Image lensImage;     // кадр после искажения/размытия (для "рыбьего глаза", подушки, тилт-шифта)

    bool gotFrame = false;
    bool noVideoWarned = false;
    juce::uint32 openedAtMs = 0;

    bool recording = false;
    bool recordedByTransport = false;
    bool prevHostPlaying = false;
    bool hostWarned = false;

    // Индикаторы звука
    enum class AudioState { off, idle, ok, noSignal };
    AudioState audioState = AudioState::off;
    float levelL = 0.0f, levelR = 0.0f;   // 0..1 по шкале дБ, с плавным спадом
    int clipHoldL = 0, clipHoldR = 0;     // сколько кадров ещё показывать красный пик
    std::array<float, 200> waveHistory {};
    int waveHead = 0;
    int64_t lastHostBlocks = 0;
    juce::uint32 lastHostBlockMs = 0;
    bool indicatorsMenuOpen = false;
    bool folderDialogOpen = false;
    std::unique_ptr<juce::FileChooser> folderChooser;
    RecordKind recordKind = RecordKind::none;
    juce::uint32 recordStartMs = 0;
    juce::String recordingInfo;
    std::unique_ptr<AvRecorder> avRecorder;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WebcamAudioProcessorEditor)
};
