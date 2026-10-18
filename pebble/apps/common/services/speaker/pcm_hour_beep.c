/* SPDX-License-Identifier: Apache-2.0 */

#include <pebble/services/speaker/pcm_hour_beep.h>

#ifdef CONFIG_SPEAKER

#include <pbl/logging/logging.h>
#include <pbl/util/math.h>

#include <pebble/services/speaker/limits.h>
#include <pebble/services/speaker/note_sequence.h>
#include <pebble/services/speaker/speaker_service.h>
#include <pebble/services/speaker/track.h>
#include <pebble/resource/resource.h>
#include <resource/resource_ids.auto.h>

#define HOUR_BEEP_SAMPLE_RATE_HZ   16000U
#define HOUR_BEEP_PCM_BYTES_PER_MS (HOUR_BEEP_SAMPLE_RATE_HZ * sizeof(int16_t) / 1000U)
#define HOUR_BEEP_BASE_NOTE        60U
#define HOUR_BEEP_VOLUME           20U

PBL_LOG_MODULE_DEFINE(service_speaker_hour_beep, CONFIG_SERVICE_SPEAKER_LOG_LEVEL);

bool speaker_service_play_hour_beep(void) {
  size_t sample_size = 0;
  const uint8_t *sample_data =
      resource_get_readonly_bytes(SYSTEM_APP, RESOURCE_ID_HOUR_BEEP_PCM, &sample_size);
  if (sample_data == nullptr || sample_size == 0 || (sample_size % sizeof(int16_t)) != 0 ||
      sample_size > SPEAKER_MAX_SAMPLE_BYTES_TOTAL) {
    PBL_LOG_ERR("Hourly beep PCM resource is missing or invalid");
    return false;
  }

  const uint32_t duration_ms = PBL_DIV_ROUND_UP(sample_size, HOUR_BEEP_PCM_BYTES_PER_MS);

  SpeakerNote note = {
    .midi_note = HOUR_BEEP_BASE_NOTE,
    .duration_ms = (uint16_t)duration_ms,
    .waveform = SpeakerWaveformSine,
    .velocity = 0,
    .reserved = 0,
  };

  SpeakerSample sample = {
    .data = sample_data,
    .num_bytes = (uint32_t)sample_size,
    .format = SpeakerPcmFormat_16kHz_16bit,
    .base_midi_note = HOUR_BEEP_BASE_NOTE,
    .loop = false,
  };

  SpeakerTrack track = {
    .notes = &note,
    .num_notes = 1,
    .sample = &sample,
  };

  return speaker_service_play_tracks(&track, 1, SpeakerPriorityNotification, HOUR_BEEP_VOLUME);
}

#else // !CONFIG_SPEAKER

bool speaker_service_play_hour_beep(void) {
  return false;
}

#endif // CONFIG_SPEAKER
