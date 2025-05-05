#!env python
"""
RPC client for room management server
"""

import argparse
import socket
import sys

from roomman_client import RoommanClient

HOST = "127.0.0.1"  # The server's hostname or IP address
PORT = 1701         # The port used by the server

def create_room(rmc, buildingname, roomname, max_persons):
    """
    Helper function to create a new room
    """
    try:
        msg, rpc_id = rmc.init_lib(default_capacity=20)
        result, _, roomid, ec = rmc.handle_response(msg, rpc_id)
        if result:
            print("Libary successfully initialized")
        else:
            print(f"Could not initialize library: {RoommanClient.error_text(ec)}")
            sys.exit()
        msg, rpc_id = rmc.create_room(buildingname, roomname, int(max_persons))
    except ValueError as e:
        print(f"Room creation failed: {e}")
        sys.exit()
    result, _, roomid, ec = rmc.handle_response(msg, rpc_id)
    if result:
        print(f"Room with ID {roomid} created")
    else:
        print(f"Could not create room: {RoommanClient.error_text(ec)}")

def delete_room(roommanclient, rid):
    """
    Helper function to delete a room
    """
    print(f"Trying to delete room with id {rid:x}")
    msgid, rpcid = roommanclient.delete_room(rid)
    success, _, _, error_code = roommanclient.handle_response(msgid, rpcid)
    if success:
        print(f"Room with ID {rid} deleted")
    else:
        print(f"Could not delete room, error code: {RoommanClient.error_text(error_code)}")

def lookup_helper(rmc, buildingname, roomname):
    """
    Peform a lookup of a room
    """
    msg, rpc_id = rmc.lookup(buildingname, roomname)
    result, roomid, _, ec = rmc.handle_response(msg, rpc_id)
    if not result:
        print(RoommanClient.error_text(ec))
        roomid = None
    return roomid

def set_capacity(rmc, roomid, max_persons):
    """
    Update the capacity of a room
    """
    info = rmc.read_entry(roomid)
    if info:
        # Update
        print(f"Trying to update room with id {roomid} to new capacity {max_persons}")
        msg, rpc_id = rmc.update_room(roomid, max_persons, info["reserved_for"])
        result, _, _, ec = rmc.handle_response(msg, rpc_id)
        if result:
            print(f"Updated room with ID {roomid}")
        else:
            print(f"Could not update room, error code: {RoommanClient.error_text(ec)}")


def prolong_reservation(rmc, roomid, duration):
    """
    Perform necessary calls and calculations to prolong the reservation of a room
    """
    info = rmc.read_entry(roomid)
    if info:
        msg, rpc_id = rmc.update_room(roomid, 0, info["reserved_for"] + duration)
        result, _, _, ec = rmc.handle_response(msg, rpc_id)
        if result:
            print(f"Updated room with ID {roomid}")
        else:
            print(f"Could not update room, error code: {RoommanClient.error_text(ec)}")

def toggle_reservation(rmc, roomid):
    """
    Trying to toggle the reservation state of a room
    """
    info = rmc.read_entry(roomid)
    if info:
        print(f"Room with ID {roomid} is currently {info['reserved']}")
        if info["reserved"] == "reserved":
            print("Clear reservation")
            msg, rpc_id = rmc.update_room(roomid, 0, 0)
        else:
            print("Set reservation duration")
            msg, rpc_id = rmc.update_room(roomid, 0, 90)
        result, _, _, ec = rmc.handle_response(msg, rpc_id)
        if result:
            print("Successful")
        else:
            print(f"Toggling failed: {RoommanClient.error_text(ec)}")

def list_rooms(roommanclient, building):
    """
    Helper function to list rooms
    """
    if len(building) == 0:
        print("List all rooms in all buildings")
        roomlist = roommanclient.list_rooms()
    else:
        print(f"List all rooms in building {building}")
        roomlist = roommanclient.list_rooms(building)

    print("Building                        Name                             "\
            "Capacity Reservation duration")
    print(92 * '=')
    for roominfo in roomlist:
        print(f'{roominfo["building"]:32}{roominfo["room"]:32} '
              f'{roominfo["capacity"]:<8} {roominfo["reserved_for"]:<8}')

def get_room_from_user():
    """
    Prompt for building and room name
    """
    building = input("building: ")
    room = input("room name: ")
    return building, room

def get_roomid_from_user(roommanclient):
    building, room = get_room_from_user()
    return lookup_helper(roommanclient, building, room)

def roomman_menu(rmc):
    """
    Run menu loop
    """
    while True:
        print(""" Commands:
        q                           - quit
        n                           - create new room
        d                           - delete a room
        l                           - list all rooms
        t                           - toggle the reservation of a room
        r                           - prolong the room reservation
        c                           - update the room capacity""")
        choice = input("> ")
        if choice == 'q':
            break
        if choice == 'n':
            print("creating a new room:")
            building, room = get_room_from_user()
            capacity = None
            while not isinstance(capacity, int):
                try:
                    capacity = int(input("capacity: "))
                except ValueError:
                    print("Not a valid number")
            create_room(rmc, building, room, capacity)
        elif choice == 'd':
            rid = get_roomid_from_user(rmc)
            if rid:
                delete_room(rmc, rid)
        elif choice == 'l':
            building = input("building (leave blank for all buildings): ")
            list_rooms(rmc, building)
        elif choice == 't':
            rid = get_roomid_from_user(rmc)
            toggle_reservation(rmc, rid)
        elif choice == 'r':
            rid = get_roomid_from_user(rmc)
            duration = None
            while not isinstance(duration, int):
                try:
                    duration = int(input("duration: "))
                except ValueError:
                    print("Not a valid number")
            prolong_reservation(rmc, rid, duration)
        elif choice == 'c':
            rid = get_roomid_from_user(rmc)
            capacity = None
            while not isinstance(capacity, int):
                try:
                    capacity = int(input("capacity: "))
                except ValueError:
                    print("Not a valid number")
            set_capacity(rmc, rid, capacity)
        else:
            print("unknown command")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description='Connect to roommanager server.')
    parser.add_argument('-s', '--server',
                        help="Address of the roommanager server",
                        default=HOST)
    parser.add_argument('-p', '--port',
                        help="TCP port of the roommanager server",
                        default=PORT)
    args = parser.parse_args()

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((args.server, int(args.port)))
        client = RoommanClient(s)

        roomman_menu(client)
