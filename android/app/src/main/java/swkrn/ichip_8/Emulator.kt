package swkrn.ichip_8

import java.nio.ByteBuffer

object Emulator {
    init {
        System.loadLibrary("native-lib")
    }

    const val SCREEN_WIDTH: Int = 64
    const val SCREEN_HEIGHT: Int = 32

    external fun createEmulator()
    external fun loadRomBytes(data: ByteArray)

    external fun start()
    external fun stop()

    external fun isPlaySound(): Boolean
    external fun setKeyboard(keycode: Byte, pressed: Boolean)
    external fun getFrameBuffer(): ByteBuffer
}