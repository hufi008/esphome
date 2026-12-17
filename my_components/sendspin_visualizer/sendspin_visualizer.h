#pragma once

#include "esphome/components/sendspin/sendspin_hub.h"

#include <sendspin/visualizer_role.h>

#include <atomic>
#include <mutex>
#include <string>
#include <vector>

namespace esphome::sendspin_visualizer {

class SendspinVisualizer final : public sendspin_::SendspinChild,
                                 public sendspin::VisualizerRoleListener {
 public:
  void setup() override;
  void loop() override;
  void dump_config() override;

  void on_visualizer_stream_started(const sendspin::VisualizerStream &stream) override;
  void on_visualizer_stream_end() override;
  void on_visualizer_stream_clear() override;

  void on_loudness(int64_t client_timestamp, uint16_t loudness) override;
  void on_beat(int64_t client_timestamp, bool downbeat) override;
  void on_f_peak(int64_t client_timestamp, uint16_t frequency_hz, uint16_t amplitude) override;
  void on_spectrum_bins(int64_t client_timestamp, std::span<const uint16_t> bins,
                        const sendspin::VisualizerSpectrumConfig &config) override;
  void on_peak(int64_t client_timestamp, uint8_t strength) override;

 protected:
  uint32_t last_log_ms_{0};

  std::atomic<uint32_t> spectrum_count_{0};
  std::atomic<uint32_t> peak_count_{0};
  std::atomic<uint32_t> beat_count_{0};
  std::atomic<uint32_t> f_peak_count_{0};
  std::atomic<uint32_t> loudness_count_{0};

  std::atomic<uint8_t> last_peak_{0};
  std::atomic<bool> last_beat_{false};
  std::atomic<uint16_t> last_frequency_hz_{0};
  std::atomic<uint16_t> last_frequency_amplitude_{0};
  std::atomic<uint16_t> last_loudness_{0};

  std::mutex spectrum_mutex_;
  std::vector<uint16_t> pending_spectrum_;
};

}  // namespace esphome::sendspin_visualizer
