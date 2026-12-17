#include "sendspin_visualizer.h"

#include "esphome/core/hal.h"
#include "esphome/core/log.h"

namespace esphome::sendspin_visualizer {

static const char *const TAG = "sendspin_visualizer";

void SendspinVisualizer::setup() {
  ESP_LOGI(TAG, "Listener initialized; waiting for a visualizer stream");
}

void SendspinVisualizer::loop() {
  const uint32_t now = millis();
  if (now - this->last_log_ms_ < 1000U) {
    return;
  }
  this->last_log_ms_ = now;

  uint32_t spectrum_count;
  std::vector<uint16_t> spectrum;
  {
    std::lock_guard<std::mutex> lock(this->spectrum_mutex_);
    spectrum_count = this->spectrum_count_.exchange(0);
    spectrum.swap(this->pending_spectrum_);
  }

  const uint32_t peak_count = this->peak_count_.exchange(0);
  const uint32_t beat_count = this->beat_count_.exchange(0);
  const uint32_t f_peak_count = this->f_peak_count_.exchange(0);
  const uint32_t loudness_count = this->loudness_count_.exchange(0);

  if (spectrum_count == 0 && peak_count == 0 && beat_count == 0 &&
      f_peak_count == 0 && loudness_count == 0) {
    return;
  }

  std::string spectrum_values = "-";
  if (!spectrum.empty()) {
    spectrum_values.clear();
    for (size_t i = 0; i < spectrum.size(); i++) {
      if (i > 0) {
        spectrum_values += ",";
      }
      spectrum_values += std::to_string(spectrum[i]);
    }
  }

  ESP_LOGI(TAG,
           "Data/1s: spectrum=%u frame(s) [%s], peak=%u frame(s) value=%d, "
           "beat=%u frame(s) downbeat=%s, f_peak=%u frame(s) %dHz/%d, "
           "loudness=%u frame(s) value=%d",
           spectrum_count, spectrum_values.c_str(), peak_count,
           this->last_peak_.load(), beat_count,
           YESNO(this->last_beat_.load()), f_peak_count,
           this->last_frequency_hz_.load(),
           this->last_frequency_amplitude_.load(), loudness_count,
           this->last_loudness_.load());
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
  this->loudness_count_.fetch_add(1, std::memory_order_relaxed);
}

void SendspinVisualizer::on_beat(int64_t, bool downbeat) {
  this->last_beat_.store(downbeat, std::memory_order_relaxed);
  this->beat_count_.fetch_add(1, std::memory_order_relaxed);
}

void SendspinVisualizer::on_f_peak(int64_t, uint16_t frequency_hz, uint16_t amplitude) {
  this->last_frequency_hz_.store(frequency_hz, std::memory_order_relaxed);
  this->last_frequency_amplitude_.store(amplitude, std::memory_order_relaxed);
  this->f_peak_count_.fetch_add(1, std::memory_order_relaxed);
}

void SendspinVisualizer::on_spectrum_bins(
    int64_t, std::span<const uint16_t> bins,
    const sendspin::VisualizerSpectrumConfig &) {
  {
    std::lock_guard<std::mutex> lock(this->spectrum_mutex_);
    this->pending_spectrum_.assign(bins.begin(), bins.end());
    this->spectrum_count_.fetch_add(1, std::memory_order_relaxed);
  }
}

void SendspinVisualizer::on_peak(int64_t, uint8_t strength) {
  this->last_peak_.store(strength, std::memory_order_relaxed);
  this->peak_count_.fetch_add(1, std::memory_order_relaxed);
}

}  // namespace esphome::sendspin_visualizer
