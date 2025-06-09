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
        # msg, rpc_id = rmc.init_lib(reset=True, default_capacity=20)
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
    # result, _, roomid, ec = rmc.handle_response(msg, rpc_id)
    result, roomid, _, ec = rmc.handle_response(msg, rpc_id)
    if result:
        print(f"Room with ID {roomid} created")
    else:
        print(f"Could not create room: {RoommanClient.error_text(ec)}")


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

def set_capacity(rmc, buildingname, roomname, max_persons):
    """
    Update the capacity of a room
    """
    roomid = lookup_helper(rmc, buildingname, roomname)
    if not roomid:
        print(f"Could not find room {roomname} in building {buildingname}")
        sys.exit()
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


def prolong_reservation(rmc, buildingname, roomname, duration):
    """
    Perform necessary calls and calculations to prolong the reservation of a room
    """
    roomid = lookup_helper(rmc, buildingname, roomname)
    if not roomid:
        print(f"Could not find room {roomname} in building {buildingname}")
        sys.exit()
    info = rmc.read_entry(roomid)
    if info:
        msg, rpc_id = rmc.update_room(roomid, 0, info["reserved_for"] + duration)
        result, _, _, ec = rmc.handle_response(msg, rpc_id)
        if result:
            print(f"Updated room with ID {roomid}")
        else:
            print(f"Could not update room, error code: {RoommanClient.error_text(ec)}")

def toggle_reservation(rmc, buildingname, roomname):
    """
    Trying to toggle the reservation state of a room
    """
    roomid = lookup_helper(rmc, buildingname, roomname)
    if not roomid:
        print(f"Could not find room {roomname} in building {buildingname}")
        sys.exit()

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


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description='Connect to roommanager server.')
    parser.add_argument('-s', '--server',
                        help="Address of the roommanager server",
                        default=HOST)
    parser.add_argument('-p', '--port',
                        help="TCP port of the roommanager server",
                        default=PORT)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('-n', '--new', nargs=3,
                        help="Create a new room",
                        action='store')
    group.add_argument('-d', '--delete', nargs=2,
                        help="Delete a room",
                        action='store', default=False)
    group.add_argument('-c', '--update_capacity', nargs=3,
                        help="Update a room's capacity",
                        action='store', default=False)
    group.add_argument('-t', '--toggle', nargs=2,
                        help="Toggle a room's reservation",
                        action='store', default=False)
    group.add_argument('-r', '--prolong_reservation', nargs=3,
                        help="Prolong the room reservation",
                        action='store', default=False)
    group.add_argument('-l', '--list', nargs='?', const=123,
                       help="List all rooms",
                       action='store')
    args = parser.parse_args()

    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.connect((args.server, int(args.port)))
        roommanclient = RoommanClient(s)

        if args.new:
            building = args.new[0]
            room = args.new[1]
            capacity = args.new[2]
            create_room(roommanclient, building, room, capacity)
        elif args.delete:
            building = args.delete[0]
            room = args.delete[1]
            rid = lookup_helper(roommanclient, building, room)
            if not rid:
                sys.exit()
            print(f"Trying to delete room with id {rid:x}")
            msgid, rpcid = roommanclient.delete_room(rid)
            success, _, _, error_code = roommanclient.handle_response(msgid, rpcid)
            if success:
                print(f"Room with ID {rid} deleted")
            else:
                print(f"Could not delete room, error code: {RoommanClient.error_text(error_code)}")
        elif args.update_capacity:
            building = args.update_capacity[0]
            room = args.update_capacity[1]
            capacity = int(args.update_capacity[2])
            set_capacity(roommanclient, building, room, capacity)
        elif args.prolong_reservation:
            building = args.prolong_reservation[0]
            room = args.prolong_reservation[1]
            reservation_duration = int(args.prolong_reservation[2])
            prolong_reservation(roommanclient, building, room, reservation_duration)
        elif args.toggle:
            building = args.toggle[0]
            room = args.toggle[1]
            toggle_reservation(roommanclient, building, room)
        elif args.list:
            if isinstance(args.list, int):
                print("List all rooms in all buildings")
                roomlist = roommanclient.list_rooms()
            else:
                building = args.list
                print(f"List all rooms in building {building}")
                roomlist = roommanclient.list_rooms(building)

            print("Building                        Name                             "\
                    "Capacity Reservation duration")
            print(92 * '=')
            for roominfo in roomlist:
                print(f'{roominfo["building"]:32}{roominfo["room"]:32} '
                      f'{roominfo["capacity"]:<8} {roominfo["reserved_for"]:<8}')
