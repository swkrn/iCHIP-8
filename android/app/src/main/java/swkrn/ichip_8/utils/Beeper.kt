package swkrn.ichip_8.utils

import android.media.AudioAttributes
import android.media.AudioFormat
import android.media.AudioManager
import android.media.AudioTrack
import kotlin.math.sin

object Beeper {

    private const val SAMPLE_RATE = 44100
    private const  val FREQ = 440.0
    private var audioTrack: AudioTrack? = null

    fun start() {
        if (audioTrack != null) return

        val bufferSize = SAMPLE_RATE
        val samples = ShortArray(bufferSize)

        for (i in samples.indices) {
            val angle = 2.0 * Math.PI * i * FREQ / SAMPLE_RATE
            samples[i] = (sin(angle) * Short.MAX_VALUE).toInt().toShort()
        }

        audioTrack = AudioTrack.Builder()
            .setAudioAttributes(
                AudioAttributes.Builder()
                    .setUsage(AudioAttributes.USAGE_MEDIA)
                    .setContentType(AudioAttributes.CONTENT_TYPE_MUSIC)
                    .setLegacyStreamType(AudioManager.STREAM_MUSIC)
                    .build()
            )
            .setAudioFormat(
                AudioFormat.Builder()
                    .setSampleRate(SAMPLE_RATE)
                    .setChannelMask(AudioFormat.CHANNEL_OUT_MONO)
                    .setEncoding(AudioFormat.ENCODING_PCM_16BIT)
                    .build()
            )
            .setBufferSizeInBytes(samples.size * 2)
            .setTransferMode(AudioTrack.MODE_STATIC)
            .build()

        audioTrack?.write(samples, 0, samples.size)
        audioTrack?.setLoopPoints(0, samples.size, -1)
        audioTrack?.play()
    }

    fun stop() {
        audioTrack?.stop()
        audioTrack?.release()
        audioTrack = null
    }
}