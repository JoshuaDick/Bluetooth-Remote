package com.example.remote

import android.annotation.SuppressLint
import android.app.Application
import android.bluetooth.BluetoothDevice
import android.bluetooth.BluetoothGatt
import android.bluetooth.BluetoothGattCallback
import android.bluetooth.BluetoothGattCharacteristic
import android.bluetooth.BluetoothManager
import android.bluetooth.BluetoothProfile
import android.bluetooth.le.ScanCallback
import android.bluetooth.le.ScanFilter
import android.bluetooth.le.ScanResult
import android.bluetooth.le.ScanSettings
import android.os.Build
import android.os.Handler
import android.os.Looper
import android.os.ParcelUuid
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.setValue
import androidx.lifecycle.AndroidViewModel
import java.util.UUID

private val SERVICE_UUID: UUID = UUID.fromString("[SERVICE_UUID]")
private val CHARACTERISTIC_UUID: UUID = UUID.fromString("[CHARACTERISTIC_UUID]")
private const val PRIVATE_KEY = "[PRIVATE_KEY]"

enum class Status(val label: String) {
    NoPermission("Bluetooth permission needed"),
    BluetoothOff("Bluetooth is off"),
    Searching("Disconnected"),
    Connecting("Connecting…"),
    Connected("Connected")
}

@SuppressLint("MissingPermission")
class BleRemote(application: Application) : AndroidViewModel(application) {

    var status by mutableStateOf(Status.NoPermission)
        private set

    private val adapter = application.getSystemService(BluetoothManager::class.java)?.adapter
    private val handler = Handler(Looper.getMainLooper())
    private var gatt: BluetoothGatt? = null
    private var characteristic: BluetoothGattCharacteristic? = null
    private var scanning = false
    private var started = false

    private val scanCallback = object : ScanCallback() {
        override fun onScanResult(callbackType: Int, result: ScanResult) {
            if (!scanning || gatt != null) return
            stopScan()
            status = Status.Connecting
            gatt = result.device.connectGatt(
                getApplication<Application>(),
                false,
                gattCallback,
                BluetoothDevice.TRANSPORT_LE
            )
        }

        override fun onScanFailed(errorCode: Int) {
            scanning = false
        }
    }

    private val gattCallback = object : BluetoothGattCallback() {
        override fun onConnectionStateChange(g: BluetoothGatt, result: Int, newState: Int) {
            if (result == BluetoothGatt.GATT_SUCCESS && newState == BluetoothProfile.STATE_CONNECTED) {
                g.discoverServices()
            } else {
                handler.post { if (gatt == g) reconnect() }
            }
        }

        override fun onServicesDiscovered(g: BluetoothGatt, result: Int) {
            val found = g.getService(SERVICE_UUID)?.getCharacteristic(CHARACTERISTIC_UUID)
            handler.post {
                if (gatt != g) return@post
                if (found == null) {
                    reconnect()
                } else {
                    characteristic = found
                    status = Status.Connected
                }
            }
        }
    }

    private val tick = object : Runnable {
        override fun run() {
            if (adapter?.isEnabled != true) {
                scanning = false
                close()
                status = Status.BluetoothOff
            } else if (gatt == null && !scanning) {
                startScan()
            }
            handler.postDelayed(this, 2000)
        }
    }

    fun start() {
        if (started) return
        started = true
        status = Status.Searching
        handler.post(tick)
    }

    @Suppress("DEPRECATION")
    fun send(command: String) {
        val g = gatt ?: return
        val c = characteristic ?: return
        val bytes = (PRIVATE_KEY + command).toByteArray()
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            g.writeCharacteristic(c, bytes, BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT)
        } else {
            c.writeType = BluetoothGattCharacteristic.WRITE_TYPE_DEFAULT
            c.value = bytes
            g.writeCharacteristic(c)
        }
    }

    override fun onCleared() {
        handler.removeCallbacks(tick)
        stopScan()
        close()
    }

    private fun startScan() {
        val scanner = adapter?.bluetoothLeScanner ?: return
        val filter = ScanFilter.Builder().setServiceUuid(ParcelUuid(SERVICE_UUID)).build()
        val settings = ScanSettings.Builder().setScanMode(ScanSettings.SCAN_MODE_LOW_LATENCY).build()
        scanner.startScan(listOf(filter), settings, scanCallback)
        scanning = true
        status = Status.Searching
    }

    private fun stopScan() {
        if (scanning && adapter?.isEnabled == true) {
            adapter?.bluetoothLeScanner?.stopScan(scanCallback)
        }
        scanning = false
    }

    private fun close() {
        gatt?.disconnect()
        gatt?.close()
        gatt = null
        characteristic = null
    }

    private fun reconnect() {
        close()
        status = Status.Searching
    }
}