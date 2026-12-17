#include "sendspin_visualizer.h"

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome::sendspin_visualizer {

static const char *const TAG = "sendspin_visualizer";

void SendspinVisualizer::setup() {
  ESP_LOGI(TAG, "Listener initialized; waiting for a visualizer stream");
}

void SendspinVisualizer::dump_config() {
  ESP_LOGCONFIG(TAG, "Native Sendspin visualizer listener");
}

void SendspinVisualizer::on_visualizer_stream_started(const sendspin::VisualizerStream &stream) {
  ESP_LOGI(TAG,
           "Stream started: rate_max=%d Hz, spectrum=%s, peak=%s, beat=%s, "
           "f_peak=%s, loudness=%s, tracks_downbeats=%s",
           stream.rate_max, YESNO(stream.spectrum), YESNO(stream.peak),
           YESNO(stream.beat), YESNO(stream.f_peak), YESNO(stream.loudness),
           YESNO(stream.tracks_downbeats));
}

void SendspinVisualizer::on_visualizer_stream_end() {
  ESP_LOGI(TAG, "Stream ended");
}

void SendspinVisualizer::on_visualizer_stream_clear() {
  ESP_LOGI(TAG, "Stream cleared");
}

void SendspinVisualizer::on_loudness(int64_t, uint16_t loudness) {
  this->last_loudness_.store(loudness, std::memory_order_relaxed);
}

void SendspinVisualizer::on_beat(int64_t, bool downbeat) {
  this->last_beat_.store(downbeat, std::memory_order_relaxed);
}

void SendspinVisualizer::on_f_peak(int64_t, uint16_t frequency_hz, uint16_t amplitude) {
  this->last_frequency_hz_.store(frequency_hz, std::memory_order_relaxed);
  this->last_frequency_amplitude_.store(amplitude, std::memory_order_relaxed);
}

void SendspinVisualizer::on_spectrum_bins(
    int64_t, std::span<const uint16_t> bins,
    const sendspin::VisualizerSpectrumConfig &) {
  {
    std::lock_guard<std::mutex> lock(this->spectrum_mutex_);
    this->pending_spectrum_.assign(bins.begin(), bins.end());
  }
}

void SendspinVisualizer::on_peak(int64_t, uint8_t strength) {
  this->last_peak_.store(strength, std::memory_order_relaxed);
}

}  // namespace esphome::sendspin_visualizer
