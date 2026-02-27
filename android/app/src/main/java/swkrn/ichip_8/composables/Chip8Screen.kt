package swkrn.ichip_8.composables

import androidx.compose.foundation.Canvas
import androidx.compose.foundation.layout.aspectRatio
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import kotlinx.coroutines.delay
import swkrn.ichip_8.Emulator
import swkrn.ichip_8.utils.Beeper

@Composable
fun Chip8Screen(modifier: Modifier) {
    var tick by remember { mutableIntStateOf(0) }
    var isPlayingSound by remember { mutableStateOf(false) }

    LaunchedEffect(Unit) {
        while (true) {
            delay(1000 / 60)
            isPlayingSound = Emulator.isPlaySound()
            tick++
        }
    }

    LaunchedEffect(isPlayingSound) {
        if (isPlayingSound) {
            Beeper.start()
        } else {
            Beeper.stop()
        }
    }

    Canvas(
        modifier = modifier
            .aspectRatio((Emulator.SCREEN_WIDTH / Emulator.SCREEN_HEIGHT).toFloat())
    ) {
        tick

        when (Emulator.isPlaySound()) {
            true -> Beeper.start()
            false -> Beeper.stop()
        }

        val frameBuffer = Emulator.getFrameBuffer()

        val width = size.width
        val height = size.height

        val pixelW = width / Emulator.SCREEN_WIDTH
        val pixelH = height / Emulator.SCREEN_HEIGHT

        drawRect(color = Color.Black)

        for (y in 0 until Emulator.SCREEN_HEIGHT) {
            for (x in 0 until Emulator.SCREEN_WIDTH) {
                val pixel = frameBuffer.get((y * Emulator.SCREEN_WIDTH) + x)
                if (pixel != 0.toByte()){
                    drawRect(
                        color = Color.White,
                        topLeft = Offset(x * pixelW, y * pixelH),
                        size = Size(pixelW, pixelH),
                    )
                }
            }
        }
    }
}