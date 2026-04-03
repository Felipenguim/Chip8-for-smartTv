package com.example.helloworld.emulator

import android.content.Context
import android.graphics.Bitmap
import android.graphics.Canvas
import android.graphics.Paint
import android.graphics.Rect
import android.os.SystemClock
import android.util.AttributeSet
import android.view.KeyEvent
import android.view.SurfaceHolder
import android.view.SurfaceView

class Chip8SurfaceView @JvmOverloads constructor(
    context: Context,
    attrs: AttributeSet? = null
) : SurfaceView(context, attrs), SurfaceHolder.Callback {

    private val jni = Chip8JNI()
    private val pixelBuffer = IntArray(64 * 32)
    private val bitmap = Bitmap.createBitmap(64, 32, Bitmap.Config.ARGB_8888)
    private val paint = Paint().apply { isFilterBitmap = false }

    private var emulatorThread: Thread? = null
    @Volatile private var running = false
    private var surfaceReady = false

    // Mapeamento D-pad / gamepad → keypad Chip-8
    private val keyMap = mapOf(
        KeyEvent.KEYCODE_DPAD_UP      to 0x2,
        KeyEvent.KEYCODE_DPAD_DOWN    to 0x8,
        KeyEvent.KEYCODE_DPAD_LEFT    to 0x4,
        KeyEvent.KEYCODE_DPAD_RIGHT   to 0x6,
        KeyEvent.KEYCODE_DPAD_CENTER  to 0x5,
        KeyEvent.KEYCODE_ENTER        to 0x5,
        KeyEvent.KEYCODE_BACK         to 0x1,
        KeyEvent.KEYCODE_BUTTON_A     to 0x1,
        KeyEvent.KEYCODE_BUTTON_B     to 0x3,
        KeyEvent.KEYCODE_BUTTON_X     to 0xA,
        KeyEvent.KEYCODE_BUTTON_Y     to 0x0,
        KeyEvent.KEYCODE_BUTTON_L1    to 0xC,
        KeyEvent.KEYCODE_BUTTON_R1    to 0xD,
        KeyEvent.KEYCODE_BUTTON_L2    to 0xE,
        KeyEvent.KEYCODE_BUTTON_R2    to 0xF,
        KeyEvent.KEYCODE_BUTTON_SELECT to 0x7,
        KeyEvent.KEYCODE_BUTTON_START  to 0x9,
        KeyEvent.KEYCODE_BUTTON_THUMBL to 0xB,
    )

    init {
        holder.addCallback(this)
        isFocusable = true
        isFocusableInTouchMode = true
    }

    fun startEmulation(romBytes: ByteArray) {
        jni.nativeCreate()
        jni.nativeLoadROM(romBytes, romBytes.size)
        running = true
        emulatorThread = Thread(::gameLoop, "Chip8Loop").also { it.start() }
    }

    fun stopEmulation() {
        running = false
        emulatorThread?.join()
        emulatorThread = null
        jni.nativeDestroy()
    }

    private fun gameLoop() {
        val targetFps = 60
        val cyclesPerFrame = 11   // ~700Hz / 60fps
        val frameNs = 1_000_000_000L / targetFps

        while (running) {
            val frameStart = SystemClock.elapsedRealtimeNanos()

            jni.nativeStep(cyclesPerFrame)
            jni.nativeGetPixels(pixelBuffer)

            if (surfaceReady) {
                bitmap.setPixels(pixelBuffer, 0, 64, 0, 0, 64, 32)
                drawFrame()
            }

            val elapsed = SystemClock.elapsedRealtimeNanos() - frameStart
            val sleepNs = frameNs - elapsed
            if (sleepNs > 0) {
                Thread.sleep(sleepNs / 1_000_000, (sleepNs % 1_000_000).toInt())
            }
        }
    }

    private fun drawFrame() {
        val sh = holder
        val canvas: Canvas = sh.lockCanvas() ?: return
        try {
            val destRect = Rect(0, 0, canvas.width, canvas.height)
            canvas.drawBitmap(bitmap, null, destRect, paint)
        } finally {
            sh.unlockCanvasAndPost(canvas)
        }
    }

    // --- SurfaceHolder.Callback ---

    override fun surfaceCreated(holder: SurfaceHolder) {
        surfaceReady = true
    }

    override fun surfaceChanged(holder: SurfaceHolder, format: Int, width: Int, height: Int) {}

    override fun surfaceDestroyed(holder: SurfaceHolder) {
        surfaceReady = false
    }

    // --- Input ---

    override fun onKeyDown(keyCode: Int, event: KeyEvent): Boolean {
        val chip8Key = keyMap[keyCode]
        if (chip8Key != null) {
            jni.nativeKeyDown(chip8Key)
            return true
        }
        return super.onKeyDown(keyCode, event)
    }

    override fun onKeyUp(keyCode: Int, event: KeyEvent): Boolean {
        val chip8Key = keyMap[keyCode]
        if (chip8Key != null) {
            jni.nativeKeyUp(chip8Key)
            return true
        }
        return super.onKeyUp(keyCode, event)
    }
}
