@file:OptIn(ExperimentalStdlibApi::class)

package swkrn.ichip_8.composables

import androidx.compose.foundation.background
import androidx.compose.foundation.gestures.detectTapGestures
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.aspectRatio
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.unit.dp

@Composable
fun Chip8Keyboard(
    onKeyDown: (Byte) -> Unit,
    onKeyUp: (Byte) -> Unit
) {
    val keys: List<Byte> = listOf(
        0x1, 0x2, 0x3, 0xC,
        0x4, 0x5, 0x6, 0xD,
        0x7, 0x8, 0x9, 0xE,
        0xA, 0x0, 0xB, 0xF,
    )

    Column(modifier = Modifier.fillMaxWidth()) {
        keys.chunked(4).forEach { rowKeys ->
            Row(Modifier.fillMaxWidth()) {
                rowKeys.forEach { keycode ->
                    KeyboardButton(
                        modifier = Modifier.weight(1f),
                        keycode = keycode,
                        onKeyDown = { onKeyDown(keycode) },
                        onKeyUp = { onKeyUp(keycode) }
                    )
                }
            }
        }
    }
}

@Composable
fun KeyboardButton(
    modifier: Modifier = Modifier,
    keycode: Byte,
    onKeyDown: () -> Unit,
    onKeyUp: () -> Unit,
) {
    Box(
        modifier = modifier
            .aspectRatio(1f)
            .background(Color.Gray, RoundedCornerShape(8.dp))
            .pointerInput(Unit) {
                detectTapGestures(
                    onPress = {
                        onKeyDown()
                        tryAwaitRelease()
                        onKeyUp()
                    }
                )
            },
        contentAlignment = Alignment.Center
    ) {
        Text(keycode.toHexString(HexFormat {
            upperCase = true
            number.removeLeadingZeros = true
        }))
    }
}
