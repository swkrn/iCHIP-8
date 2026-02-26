package swkrn.ichip_8

import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.padding
import androidx.compose.material3.Scaffold
import androidx.compose.ui.Modifier
import swkrn.ichip_8.composables.Chip8Keyboard
import swkrn.ichip_8.composables.Chip8Screen
import swkrn.ichip_8.ui.theme.ICHIP8Theme

class MainActivity : ComponentActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        Emulator.createEmulator()
        Emulator.loadRomBytes(
            baseContext.assets
                .open("br8kout.ch8")
                .readBytes()
        )
        Emulator.start()

        enableEdgeToEdge()
        setContent {
            ICHIP8Theme {
                Scaffold { contentPadding ->
                    Column(
                        modifier = Modifier.fillMaxSize(),
                        verticalArrangement = Arrangement.SpaceAround,
                    ) {
                        Chip8Screen(
                            modifier = Modifier
                                .padding(contentPadding)
                        )
                        Chip8Keyboard(
                            onKeyDown = { Emulator.setKeyboard(it, true) },
                            onKeyUp = { Emulator.setKeyboard(it, false) },
                        )
                    }
                }
            }
        }
    }
}