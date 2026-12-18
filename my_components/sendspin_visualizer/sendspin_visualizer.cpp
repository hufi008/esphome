#include "sendspin_visualizer.h"

#include "esphome/core/log.h"

namespace esphome::sendspin_visualizer {

static const char *const TAG = "sendspin_visualizer";

void SendspinVisualizer::setup() {
  ESP_LOGI(TAG, "Native visualizer role listener initialized");
}

void SendspinVisualizer::dump_config() {
  ESP_LOGCONFIG(TAG, "Native Sendspin visualizer role (no data types requested)");
}

void SendspinVisualizer::on_visualizer_stream_started(const sendspin::VisualizerStream &stream) {
  ESP_LOGI(TAG,
           "Stream started: rate_max=%u Hz, spectrum=%s, peak=%s, beat=%s, "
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

}  // namespace esphome::sendspin_visualizer
