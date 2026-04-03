package com.example.helloworld

import android.os.Bundle
import android.view.KeyEvent
import android.view.WindowManager
import androidx.activity.ComponentActivity
import com.example.helloworld.emulator.Chip8SurfaceView

class EmulatorActivity : ComponentActivity() {

    companion object {
        const val EXTRA_ROM_NAME = "rom_name"
    }

    private lateinit var surfaceView: Chip8SurfaceView
    private var emulationStarted = false

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
        surfaceView = Chip8SurfaceView(this)
        setContentView(surfaceView)
    }

    override fun onResume() {
        super.onResume()
        if (!emulationStarted) {
            val romName = intent.getStringExtra(EXTRA_ROM_NAME) ?: return
            val romBytes = assets.open("roms/$romName").use { it.readBytes() }
            surfaceView.startEmulation(romBytes)
            emulationStarted = true
        }
    }

    override fun onPause() {
        super.onPause()
        surfaceView.stopEmulation()
        emulationStarted = false
    }

    override fun onKeyDown(keyCode: Int, event: KeyEvent): Boolean {
        return surfaceView.onKeyDown(keyCode, event) || super.onKeyDown(keyCode, event)
    }

    override fun onKeyUp(keyCode: Int, event: KeyEvent): Boolean {
        return surfaceView.onKeyUp(keyCode, event) || super.onKeyUp(keyCode, event)
    }
}
