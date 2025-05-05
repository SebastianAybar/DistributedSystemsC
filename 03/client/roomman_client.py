"""
Module to implement the Room Manager RPC protocol.
"""

# Copyright (C) 2023-2025 Oliver Hahm <oliver.hahm@fb2.fra-uas.de>
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the GNU Lesser General Public
# License as published by the Free Software Foundation; either
# version 2.1 of the License, or (at your option) any later version.
#
# This library is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with this library; if not, write to the Free Software
# Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
# 02110-1301 USA

import logging

ROOMMAN_VERSION = 0xc9
""" Protocol version number """

ROOMMAN_MAX_NAME = 32
""" Maximum string length """

ROOMMAN_RPC_FUNCID_INIT         = 0x0001
ROOMMAN_RPC_FUNCID_CREATE       = 0x0002
ROOMMAN_RPC_FUNCID_DELETE       = 0x0003
ROOMMAN_RPC_FUNCID_UPDATE       = 0x0004
ROOMMAN_RPC_FUNCID_LOOKUP       = 0x0005
ROOMMAN_RPC_FUNCID_READENTRY    = 0x0006
ROOMMAN_RPC_FUNCID_DIRECTORY    = 0x0007
""" RPC IDs """

class RoommanClient:
    """ The room manager client main class

    Defines all callers and response handlers
    """

    ROOMMAN_ERR_INVALID_ROOM    = -1
    ROOMMAN_ERR_DUPLICATE       = -2
    ROOMMAN_ERR_NAME_TOO_LONG   = -3
    ROOMMAN_ERR_STORE           = -101
    ROOMMAN_ERR_DATABASE_CORRUPT= -102

    def __init__(self, s):
        """ The room manager client constructor.

        :param s The socket used to connect to the server.
        """
        self.socket = s
        self.msgid = 0
        self.outbuf = bytes()
        self.logger = logging.getLogger('')
        self.logger.setLevel(logging.INFO)
        ch = logging.StreamHandler()
        ch.setLevel(logging.DEBUG)
        self.logger.addHandler(ch)

    @staticmethod
    def __get_payload_len(rpcid):
        """ Calculate the payload length for the various RPCs.

        :param rpcid    The ID of the RPC.
        """
        result = 0
        if rpcid == ROOMMAN_RPC_FUNCID_INIT:
            result = 2 + 2
        elif rpcid == ROOMMAN_RPC_FUNCID_CREATE:
            result = ROOMMAN_MAX_NAME + ROOMMAN_MAX_NAME + 2
        elif rpcid in [ROOMMAN_RPC_FUNCID_DELETE, ROOMMAN_RPC_FUNCID_READENTRY]:
            result = 4
        elif rpcid == ROOMMAN_RPC_FUNCID_UPDATE:
            result = 4 + 2 + 4
        elif rpcid == ROOMMAN_RPC_FUNCID_LOOKUP:
            result = ROOMMAN_MAX_NAME + ROOMMAN_MAX_NAME
        elif rpcid == ROOMMAN_RPC_FUNCID_DIRECTORY:
            result = 4 + ROOMMAN_MAX_NAME + ROOMMAN_MAX_NAME
        return result


    def __sendall(self):
        """ Send the entire buffer via the socket. """
        self.socket.sendall(self.outbuf)
        self.outbuf = bytes()

    def append_outbuf(self, data, numbytes=1, sign=False):
        """ Append bytes (in network byte order) to the output buffer.

        :param data     The bytes to append.
        :param numbytes The number of appended bytes.
        :param sign     Whether to send the bytes signed or unsigned.
        """
        self.outbuf += data.to_bytes(length=numbytes, signed=sign, byteorder='big')

    def set_version(self):
        """ The the version field for the header. """
        self.append_outbuf(ROOMMAN_VERSION)

    def __set_flags(self, resp=False, error=False):
        """ Set header flags.

        :param resp     The response flag.
        :param error    The error flag.
        """
        flags = 0
        if resp:
            flags |= 0x01
        if error:
            flags |= 0x02
        self.append_outbuf(flags)

    def set_msgid(self):
        """ Set the message ID.

        :return The latest message ID sent.
        """
        self.append_outbuf(self.msgid, 2)
        current_id = self.msgid
        self.msgid += 1
        return current_id

    def set_payload_len(self, numbytes):
        """ Set the payload length field in the header.

        :param numbytes The bytes in the payload.
        """
        self.append_outbuf(numbytes, 2)

    def set_rpcid(self, rpcid):
        """ Set the RPC ID.

        :param rpcid   The RPC ID in the header to set.
        """
        self.append_outbuf(rpcid, 2)

    def set_header(self, rpcid):
        """ Construct the entire header of a packet.

        :param rpcid    The RPC ID in the header to set.

        :return The latest message ID sent.
        """
        self.set_version()
        self.__set_flags()
        msgid = self.set_msgid()
        self.set_payload_len(RoommanClient.__get_payload_len(rpcid))
        self.set_rpcid(rpcid)
        return msgid

    def add_string(self, string):
        """ Add a string to the output buffer.

        :param string   The string to be sent as bytes.
        """
        byte_string = string.encode("ASCII")
        padding_bytes = ROOMMAN_MAX_NAME - len(byte_string)
        if padding_bytes < 0:
            raise ValueError("Name too long")
        self.outbuf += byte_string
        self.append_outbuf(0, padding_bytes)

    def init_lib(self, reset=False, default_capacity=20):
        """ Initialize the room manager database.

        :param reset Reset the database iff set to True.
        :param default_capacity Default capactiy for newly created rooms.

        :returns:
            - msgid - The latest message ID sent.
            - rpcid - The ID of the RPC call.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_INIT)
        reset_param = 0
        if reset:
            reset_param = 1
        self.append_outbuf(reset_param, 2)
        self.append_outbuf(default_capacity, 2)
        self.__sendall()
        return msgid, ROOMMAN_RPC_FUNCID_INIT

    def create_room(self, building, room, capacity):
        """ Construct and send the RPC to create a new room.

        :param building     The building's name for the new room.
        :param room         The room's name.
        :param capacity     The capacity of the room.

        :returns:
            - msgid - The latest message ID sent.
            - rpcid - The ID of the RPC call.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_CREATE)
        self.add_string(building)
        self.add_string(room)
        self.append_outbuf(capacity, 2)
        self.__sendall()
        return msgid, ROOMMAN_RPC_FUNCID_CREATE

    def delete_room(self, rid):
        """ Construct and send the RPC to delete a room.

        :param rid   The room ID.

        :returns:
            - msgid - The latest message ID sent.
            - rpcid - The ID of the RPC call.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_DELETE)
        self.append_outbuf(rid, 4)
        self.__sendall()
        return msgid, ROOMMAN_RPC_FUNCID_DELETE

    def update_room(self, rid, capacity, reservation_duration):
        """ Construct and send the RPC to update a room's capacity and/or
        reservation duration.

        :param rid                  The room ID.
        :param capacity             The new capacity.
        :param reservation_duration The new duration of the room reservation.

        :returns:
            - msgid - The latest message ID sent.
            - rpcid - The ID of the RPC call.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_UPDATE)
        self.append_outbuf(rid, 4)
        self.append_outbuf(capacity, 2)
        self.append_outbuf(reservation_duration, 4)
        self.__sendall()
        return msgid, ROOMMAN_RPC_FUNCID_UPDATE

    def lookup(self, building, room):
        """ Construct and send the RPC to perform a lookup for a room.

        :param building     The building's name for the new room.
        :param room         The room's name.

        :returns:
            - msgid - The latest message ID sent.
            - rpcid - The ID of the RPC call.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_LOOKUP)
        self.add_string(building)
        self.add_string(room)
        self.__sendall()
        return msgid, ROOMMAN_RPC_FUNCID_LOOKUP

    def read_entry(self, rid):
        """ Construct and send the RPC to read an entry from the database.
        This function also retrieves and parses the response.

        :param rid  The room ID.

        :returns A roominfo dictionary. The dictionary contains the
                 following keys:
            - reserved - Indicating the reservation state of the room as
                         text ("reserved"/"free")
            - building - The building name of the room.
            - room - The room name.
            - capacity - The room's capacity.
            - reserved_for - The reservation duration for the room.
        :returns None If the room information cannot be retrieved.
        """
        msgid = self.set_header(ROOMMAN_RPC_FUNCID_READENTRY)
        self.append_outbuf(rid, 4)
        self.__sendall()
        success, _, outparams, _ = \
                self.handle_response(msgid, ROOMMAN_RPC_FUNCID_READENTRY)
        if success:
            if len(outparams) != 5:
                raise ValueError("Invalid response to readentry call")

            roominfo = {}
            roominfo["building"] = outparams[0].strip('\0')
            roominfo["room"] = outparams[1].strip('\0')
            roominfo["capacity"] = int(outparams[2])
            roominfo["reserved_for"] = int(outparams[3])
            if roominfo["reserved_for"]  == 0:
                roominfo["reserved"] = "free"
            else:
                roominfo["reserved"] = "reserved"
            self.logger.debug("Found room %s in building %s with capacity %i,"\
                              " currently %s", roominfo["room"],
                              roominfo["building"], roominfo["capacity"],
                              roominfo["reserved"])
            return roominfo
        return None

    def list_rooms(self, building=""):
        """ Construct and send all required calls to iterate over all
        rooms for a given building. If no building is specified all rooms
        are retrieved.

        :param building     Optional building name.

        :returns A list of room information dictionaries (see
                 @ref read_entry for more details on the dictionary)
        """
        fdptr = -1
        rooms = []
        while True:
            msgid = self.set_header(ROOMMAN_RPC_FUNCID_DIRECTORY)
            self.logger.debug("Sending fdptr %i", fdptr)
            self.append_outbuf(fdptr, 4, True)
            self.add_string(building)
            self.add_string("")
            self.__sendall()
            success, result, outparams, _ = \
                    self.handle_response(msgid, ROOMMAN_RPC_FUNCID_DIRECTORY)
            if success:
                if len(outparams) != 2:
                    raise ValueError("Invalid response to directory call")
                rid = result
                fdptr = outparams[0]
                rooms.append(self.read_entry(rid))
            else:
                break
        return rooms

    @staticmethod
    def int_from_byte(b, sign=False):
        """ Static function to convert bytes (in network byte order) into an integer.

        :param b    The bytes to convert.
        :param sign Whether the integer shall be signed or unsigned.

        :return The integer value.
        """
        return int.from_bytes(b, byteorder='big', signed=sign)

    def __parse_roomid(self, data):
        """ Parse a room ID from bytes (in network byte order).

        :param data     The bytes to convert.

        :return A room ID.
        """
        return RoommanClient.int_from_byte(data)

    def __parse_header(self, data, msgid, rpcid):
        """ Parse a packet header.

        :param data     The bytes to parse.
        :param msgid    The expected message ID.
        :param rpcid    The expected RPC ID.

        :returns True if the error flag is not set, False otherwise.
        """
        success = True
        if data[0] != ROOMMAN_VERSION:
            raise ValueError("Received invalid response (Version field)")
        if (data[1] & 0x01) != 0x01:
            raise ValueError("Received invalid response (Response flag not set)")
        if (data[1] & 0x02) == 0x02:
            self.logger.debug("Received an error")
            success = False
        msgid_received = RoommanClient.int_from_byte(data[2:4])
        if msgid_received != msgid:
            raise ValueError(f"Unexpected message ID, expected {msgid}, " \
                             f"found {msgid_received}")
        RoommanClient.int_from_byte(data[4:6])
        rpcid_received = RoommanClient.int_from_byte(data[6:8])
        if rpcid_received != rpcid:
            raise ValueError(f"Wrong RPC ID, expected {rpcid}, found {rpcid_received}")
        return success

    def __parse_data(self, data, rpcid):
        """ Parse the payload of a packet.

        :param data     The bytes to parse.
        :param rpcid    The corresponding RPC ID.

        :return RPC specific information.
        """
        # Get return value first
        if rpcid in [ROOMMAN_RPC_FUNCID_CREATE, ROOMMAN_RPC_FUNCID_LOOKUP, \
                ROOMMAN_RPC_FUNCID_DIRECTORY]:
            result = RoommanClient.int_from_byte(data[0:4])
        else:
            result = RoommanClient.int_from_byte(data[0:2])
        outparams = None
        if rpcid == ROOMMAN_RPC_FUNCID_READENTRY:
            building = data[2:34].decode("ASCII")
            room = data[34:66].decode("ASCII")
            occupied = RoommanClient.int_from_byte(data[66:68])
            capacity = RoommanClient.int_from_byte(data[68:70])
            reserved_by = data[70:102].decode("ASCII")
            outparams = (building, room, occupied, capacity, reserved_by)
        elif rpcid == ROOMMAN_RPC_FUNCID_DIRECTORY:
            fdptr = RoommanClient.int_from_byte(data[2:6])
            rid = self.__parse_roomid(data[6:10])
            outparams = (rid, fdptr)
        return result, outparams

    def handle_response(self, msgid, rpcid):
        """ Receive information over the socket and parse the packet.

        :param msgid    The expected message ID.
        :param rpcid    The expected RPC ID.

        :returns:
            - success: Is True if the error flag is not set, False otherwise.
            - retval: The RPC dependent return value(s).
            - errorcode: The error code if the error flag was set, None otherwise.
        """
        data = self.socket.recv(1024)
        success = self.__parse_header(data, msgid, rpcid)
        retval = None
        outparams = None
        if success:
            retval, outparams = self.__parse_data(data[8:], rpcid)
        error_code = None
        if not success:
            error_code = RoommanClient.int_from_byte(data[8:10], sign=True)
            self.logger.debug("Got error code %d", error_code)
        self.logger.debug(f"Received {data!r}")
        return success, retval, outparams, error_code

    @staticmethod
    def error_text(errorcode):
        """ Static function that returns the error description as a string.

        :param errorcode    The error code to represent.

        :returns A string representation.
        """

        errortext = "Unknown error"
        if errorcode == RoommanClient.ROOMMAN_ERR_INVALID_ROOM:
            errortext = "Invalid room number"
        elif errorcode == RoommanClient.ROOMMAN_ERR_DUPLICATE:
            errortext = "Room ID is duplicate"
        elif errorcode == RoommanClient.ROOMMAN_ERR_NAME_TOO_LONG:
            errortext = "Provided name is too long"
        elif errorcode == RoommanClient.ROOMMAN_ERR_STORE:
            errortext = "Error while storing the room information in the database"
        elif errorcode == RoommanClient.ROOMMAN_ERR_DATABASE_CORRUPT:
            errortext = "Database corrupted"
        return errortext
