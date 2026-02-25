package swkrn.ichip_8

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.layout.aspectRatio
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Scaffold
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import kotlinx.coroutines.delay
import swkrn.ichip_8.ui.theme.ICHIP8Theme

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        Emulator.createEmulator()
        Emulator.loadRomBytes(
            baseContext.assets.open("br8kout.ch8").use { input ->
                input.readBytes()
            }
        )
        Emulator.start()

        enableEdgeToEdge()
        setContent {
            ICHIP8Theme {
                Scaffold { contentPadding ->
                    Chip8Screen(
                        modifier = Modifier
                            .padding(contentPadding)
                    )
                }

            }
        }
    }
}

@Composable
fun Chip8Screen(modifier: Modifier) {
    var tick by remember { mutableIntStateOf(0) }

    LaunchedEffect(Unit) {
        while (true) {
            delay(1000 / 60)
            tick++
        }
    }

    Canvas(
        modifier = modifier
            .aspectRatio((Emulator.SCREEN_WIDTH / Emulator.SCREEN_HEIGHT).toFloat())
    ) {
        tick
        val frameBuffer = Emulator.getFrameBuffer()

        val width = size.width
        val height = size.height

        val pixelW = width / Emulator.SCREEN_WIDTH
        val pixelH = height / Emulator.SCREEN_HEIGHT

        drawRect(color = Color.White)

        for (y in 0 until Emulator.SCREEN_HEIGHT) {
            for (x in 0 until Emulator.SCREEN_WIDTH) {
                val pixel = frameBuffer.get((y * Emulator.SCREEN_WIDTH) + x)
                if (pixel != 0.toByte()){
                    drawRect(
                        color = Color.Black,
                        topLeft = Offset(x * pixelW, y * pixelH),
                        size = Size(pixelW, pixelH),
                    )
                }
            }
        }
    }
}