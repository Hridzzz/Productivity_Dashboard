import socket
import spotipy
import json
import os
import time
import threading
import customtkinter
from spotipy.oauth2 import SpotifyOAuth
from dotenv import load_dotenv

load_dotenv()

PORT = 5000
HOST = "todo.local"
SCOPE = "user-read-currently-playing user-read-playback-state"

sp = spotipy.Spotify(auth_manager=SpotifyOAuth(scope=SCOPE))


def get_spotify_state(sp_client):
    current = sp_client.current_playback()
    if current and current.get("item"):
        artist = current["item"]["artists"][0]["name"]
        song = current["item"]["name"]
        playing = current["is_playing"]
        return song, artist, playing
    return "Nothing Playing", "", False


def send_block(todo, song, artist, playing):
    def _send():
        block = {
            "todos": todo,
            "song": song,
            "artist": artist,
            "playing": playing,
        }
        payload = (json.dumps(block) + "\n").encode("utf-8")
        try:
            with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
                s.settimeout(2)
                s.connect((HOST, PORT))
                s.sendall(payload)
                print("Sent:", payload)
        except Exception as e:
            print("Send error:", e)

    threading.Thread(target=_send, daemon=True).start()


class EntryFrame(customtkinter.CTkScrollableFrame):
    def __init__(self, master, on_change=None, **kwargs):
        super().__init__(master, **kwargs)
        self.check_boxes = []
        self.on_change = on_change
        self.load_tasks()

    def add_task(self, text, save=True):
        cb = customtkinter.CTkCheckBox(self, text=text)
        cb.configure(command=lambda c=cb: self.delete_task(c))
        cb.pack(anchor="w", padx=5, pady=2)
        self.check_boxes.append(cb)
        if save:
            self.sync_all()

    def delete_task(self, cb):
        self.check_boxes.remove(cb)
        cb.destroy()
        self.sync_all()

    def get_todo_dict(self):
        return {
            str(i): {"text": cb.cget("text")}
            for i, cb in enumerate(self.check_boxes, start=1)
        }

    def sync_all(self):
        data = self.get_todo_dict()
        with open("tasks.json", "w") as f:
            json.dump(data, f, indent=2)
        if self.on_change:
            self.on_change(data)

    def load_tasks(self):
        if not os.path.exists("tasks.json"):
            return
        with open("tasks.json", "r") as f:
            data = json.load(f)
        for task in data.values():
            # Handles both {"text": "..."} and older plain string entries
            text = task["text"] if isinstance(task, dict) else str(task)
            self.add_task(text, save=False)


class App(customtkinter.CTk):
    def __init__(self):
        super().__init__()
        self.title("Workflow")
        self.geometry("480x260")
        self.grid_columnconfigure(0, weight=1)
        self.grid_rowconfigure(2, weight=1)

        # Shared state for ESP32 payload
        self.song = "Nothing Playing"
        self.artist = ""
        self.playing = False

        self.entry = customtkinter.CTkEntry(self, placeholder_text="Add Task")
        self.entry.grid(row=0, column=0, padx=10, pady=(10, 10), sticky="ew")

        self.submit = customtkinter.CTkButton(self, text="Create", command=self.create_task)
        self.submit.grid(row=1, column=0, padx=10, pady=(0, 5), sticky="e")

        self.tasks = EntryFrame(
            self,
            on_change=self.on_tasks_changed,
            label_text="Tasks",
        )
        self.tasks.grid(row=2, column=0, sticky="nsew", padx=10, pady=(0, 10))

        self.current_todo = self.tasks.get_todo_dict()

        # Start a Spotify polling instance in the background
        threading.Thread(target=self.spotify_loop, daemon=True).start()

    def create_task(self):
        text = self.entry.get().strip()
        if not text:
            return
        self.entry.delete(0, "end")
        self.tasks.add_task(text)

    def on_tasks_changed(self, data):
        self.current_todo = data
        send_block(self.current_todo, self.song, self.artist, self.playing)

    def spotify_loop(self):
        last_state = None
        while True:
            try:
                song, artist, playing = get_spotify_state(sp)
                state = (song, artist, playing)
                if state != last_state:
                    self.song, self.artist, self.playing = state
                    send_block(self.current_todo, self.song, self.artist, self.playing)
                    last_state = state
            except Exception as e:
                print("Spotify error:", e)
            time.sleep(2)


if __name__ == "__main__":
    app = App()
    app.mainloop()