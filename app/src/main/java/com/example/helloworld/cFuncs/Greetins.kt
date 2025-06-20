package com.example.helloworld.cFuncs

class Greetins{

    external fun hello(): String

    companion object {
        init {
            System.loadLibrary("helloworld")
        }
    }
}