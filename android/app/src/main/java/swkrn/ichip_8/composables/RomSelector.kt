package swkrn.ichip_8.composables

import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.material3.Button
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.platform.LocalContext

@Composable
fun RomSelector(
    onRomLoaded: (ByteArray) -> Unit,
) {
    val context = LocalContext.current

    val launcher = rememberLauncherForActivityResult(
        contract = ActivityResultContracts.GetContent()
    ) { uri ->
        uri?.let {
            val bytes = context.contentResolver
                .openInputStream(it)
                ?.readBytes()

            bytes?.let(onRomLoaded)
        }
    }

    Button(
        onClick = {
            launcher.launch("*/*")
        }
    ) {
        Text("Load ROM")
    }
}