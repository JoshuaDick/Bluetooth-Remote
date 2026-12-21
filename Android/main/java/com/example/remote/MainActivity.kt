package com.example.remote

import android.Manifest
import android.content.pm.PackageManager
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.SystemBarStyle
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.activity.result.contract.ActivityResultContracts
import androidx.activity.viewModels
import androidx.compose.foundation.background
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.statusBarsPadding
import androidx.compose.foundation.lazy.grid.GridCells
import androidx.compose.foundation.lazy.grid.GridItemSpan
import androidx.compose.foundation.lazy.grid.LazyVerticalGrid
import androidx.compose.foundation.lazy.grid.items
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.*
import androidx.compose.material.icons.filled.*
import androidx.compose.material3.FilledTonalButton
import androidx.compose.material3.Icon
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.unit.dp
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.darkColorScheme
import androidx.compose.material3.ButtonDefaults

data class RemoteButton(val label: String, val command: String, val icon: ImageVector)

val sections = listOf(
    "Power" to listOf(
        RemoteButton("Power", "Power", Icons.Filled.PowerSettingsNew),
        RemoteButton("On", "PowerOn", Icons.Filled.ToggleOn),
        RemoteButton("Off", "PowerOff", Icons.Filled.ToggleOff),
        RemoteButton("Sleep", "Sleep", Icons.Filled.Snooze)
    ),
    "Volume" to listOf(
        RemoteButton("Vol -", "VolumeDown", Icons.AutoMirrored.Filled.VolumeDown),
        RemoteButton("Mute", "Mute", Icons.AutoMirrored.Filled.VolumeOff),
        RemoteButton("Vol +", "VolumeUp", Icons.AutoMirrored.Filled.VolumeUp),
        RemoteButton("Balance L", "BalanceLeft", Icons.AutoMirrored.Filled.KeyboardArrowLeft),
        RemoteButton("Balance R", "BalanceRight", Icons.AutoMirrored.Filled.KeyboardArrowRight),
        RemoteButton("Speaker A", "SpeakerA", Icons.Filled.Speaker),
        RemoteButton("Speaker B", "SpeakerB", Icons.Filled.Speaker)
    ),
    "Input" to listOf(
        RemoteButton("Line 1", "Line1", Icons.Filled.SettingsInputComponent),
        RemoteButton("Line 2", "Line2", Icons.Filled.SettingsInputComponent),
        RemoteButton("Line 3", "Line3", Icons.Filled.SettingsInputComponent),
        RemoteButton("CD", "CD", Icons.Filled.Album),
        RemoteButton("Tuner", "Tuner", Icons.Filled.Radio),
        RemoteButton("Bluetooth", "Bluetooth", Icons.Filled.Bluetooth)
    ),
    "Playback" to listOf(
        RemoteButton("Previous", "PrevTrack", Icons.Filled.SkipPrevious),
        RemoteButton("Play/Pause", "PlayPause", Icons.Filled.PlayArrow),
        RemoteButton("Next", "NextTrack", Icons.Filled.SkipNext)
    ),
    "Radio" to listOf(
        RemoteButton("Band", "Band", Icons.Filled.SettingsInputAntenna),
        RemoteButton("Tune -", "TuningDown", Icons.Filled.FastRewind),
        RemoteButton("Tune +", "TuningUp", Icons.Filled.FastForward),
        RemoteButton("Preset -", "PresetPrev", Icons.Filled.Remove),
        RemoteButton("Preset +", "PresetNext", Icons.Filled.Add)
    ),
    "Settings" to listOf(
        RemoteButton("Menu", "Menu", Icons.Filled.Menu),
        RemoteButton("Enter", "Enter", Icons.Filled.Check),
        RemoteButton("Info", "Info", Icons.Filled.Info),
        RemoteButton("Dimmer", "Dimmer", Icons.Filled.BrightnessMedium)
    )
)

class MainActivity : ComponentActivity() {

    private val remote: BleRemote by viewModels()

    private val permissions = arrayOf(
        Manifest.permission.BLUETOOTH_SCAN,
        Manifest.permission.BLUETOOTH_CONNECT
    )

    private val permissionLauncher =
        registerForActivityResult(ActivityResultContracts.RequestMultiplePermissions()) { granted ->
            if (granted.values.all { it }) remote.start()
        }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge(
            statusBarStyle = SystemBarStyle.dark(android.graphics.Color.TRANSPARENT),
            navigationBarStyle = SystemBarStyle.dark(android.graphics.Color.TRANSPARENT)
        )
        if (permissions.all { checkSelfPermission(it) == PackageManager.PERMISSION_GRANTED }) {
            remote.start()
        } else {
            permissionLauncher.launch(permissions)
        }
        setContent {
            MaterialTheme(
                colorScheme = darkColorScheme(
                    primary = Color.White,
                    onPrimary = Color.Black,
                    background = Color.Black,
                    onBackground = Color.White,
                    surface = Color.Black,
                    onSurface = Color.White,
                    outline = Color.White
                )
            ) {
                RemoteScreen(remote.status, remote::send)
            }
        }
    }
}

@Composable
fun RemoteScreen(status: Status, onCommand: (String) -> Unit) {
    val connected = status == Status.Connected
    Surface(Modifier.fillMaxSize()) {
        Column {
            Text(
                text = status.label,
                color = Color.White,
                fontWeight = FontWeight.Bold,
                textAlign = TextAlign.Center,
                modifier = Modifier
                    .fillMaxWidth()
                    .background(if (connected) Color(0xFF4CAF50) else Color(0xFFF44336))
                    .statusBarsPadding()
                    .padding(12.dp)
            )
            LazyVerticalGrid(
                columns = GridCells.Adaptive(96.dp),
                modifier = Modifier.navigationBarsPadding(),
                contentPadding = PaddingValues(12.dp),
                horizontalArrangement = Arrangement.spacedBy(8.dp),
                verticalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                sections.forEach { (title, buttons) ->
                    item(span = { GridItemSpan(maxLineSpan) }) {
                        Text(
                            text = title,
                            style = MaterialTheme.typography.titleMedium,
                            modifier = Modifier.padding(top = 8.dp)
                        )
                    }
                    items(buttons) { button ->
                        FilledTonalButton(
                            onClick = { onCommand(button.command) },
                            enabled = connected,
                            shape = MaterialTheme.shapes.medium,
                            contentPadding = PaddingValues(4.dp),
                            colors = ButtonDefaults.filledTonalButtonColors(
                                containerColor = Color(0xFFFFFFFF),
                                contentColor = Color(0xFF000000),
                                disabledContainerColor = Color(0xFFE0E0E0),
                                disabledContentColor = Color(0xFF9E9E9E)
                            ),
                            modifier = Modifier
                                .fillMaxWidth()
                                .height(80.dp)
                                .background(Color(0xFF000000))

                        ) {
                            Column(horizontalAlignment = Alignment.CenterHorizontally) {
                                Icon(button.icon, contentDescription = null, tint = Color.Black)
                                Text(
                                    text = button.label,
                                    color = Color.Black,
                                    style = MaterialTheme.typography.labelMedium,
                                    textAlign = TextAlign.Center
                                )
                            }
                        }
                    }
                }
            }
        }
    }
}