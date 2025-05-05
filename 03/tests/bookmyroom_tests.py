#!/usr/bin/env python3
"""
Roomman RPC test suite
"""

import os
import shutil
import socket
import time
import unittest
from subprocess import DEVNULL, STDOUT, Popen

import pexpect

from roomman_client import RoommanClient

OUTPUT = DEVNULL

def prepare_database(database):
    """
    Prepare the test database
    """
    try:
        os.unlink("roommanfile.dat")
    except FileNotFoundError:
        pass
    try:
        shutil.copy(f"tests/{database}.dat", "roommanfile.dat")
    except FileNotFoundError:
        pass

class Suite01UsageTests(unittest.TestCase):
    """
    Test correct usage checks
    """
    def test_wrongparam(self):
        """
        Test if wrong parameters are checked
        """
        expected_output = 'Usage: '
        child = pexpect.spawn('./bookmyroom_server -x')
        child.expect(expected_output, timeout=1)

    def test_missinghost(self):
        """
        Test for missing host argument
        """
        expected_output = 'Usage: '
        child = pexpect.spawn('./bookmyroom_server -h')
        child.expect(expected_output, timeout=1)

    def test_missingport(self):
        """
        Test for missing port argument
        """
        expected_output = 'Usage: '
        child = pexpect.spawn('./bookmyroom_server -p')
        child.expect(expected_output, timeout=1)

class Suite02ConnectionTests(unittest.TestCase):
    """
    Connection tests
    """
    def test_01_default_success(self):
        """
        Successful connection
        """
        p = Popen(["./bookmyroom_server"], stdout=OUTPUT, stderr=STDOUT)
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            time.sleep(.1)
            try:
                s.connect(("localhost", 1701))
            except ConnectionRefusedError:
                p.terminate()
                p.wait()
                self.fail("Connection failed!")
        p.terminate()
        p.wait()

    def test_02_default_fail(self):
        """
        Connect to wrong port
        """
        p = Popen(["./bookmyroom_server", "-p", "1702"], stdout=OUTPUT, stderr=STDOUT)
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            time.sleep(.1)
            with self.assertRaises(ConnectionRefusedError):
                s.connect(("localhost", 1701))
        p.terminate()
        p.wait()

class Suite03ProtocolTests(unittest.TestCase):
    """
    Protocol tests
    """
    BUILDING_0 = "BCN"
    BUILDING_1 = "HOST"
    BUILDING_2 = "Gebaeude1"
    BUILDING_INVALID = "Messeturm"
    ROOM_0 = "331"
    ROOM_1 = "Tagungsraum"
    ROOM_2 = "234"
    ROOM_INVALID = "Privat"
    DURATION_0 = 0
    DURATION_1 = 21
    DURATION_2 = 12
    CAPACITY_0 = 60
    CAPACITY_1 = 20
    CAPACITY_2 = 32
    HASH_0 = 0x50486d57
    HASH_1 = 0x4c1db98
    HASH_INVALID = 123456768
    USER = "johndoe"

    @classmethod
    def setUpClass(cls):
        try:
            os.replace("roommanfile.dat", "roommanfile.dat.bak")
        except FileNotFoundError:
            pass
        cls.p = Popen(["./bookmyroom_server"], stdout=OUTPUT, stderr=STDOUT)
        time.sleep(.1)
        cls.s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        cls.s.connect(("localhost", 1701))
        cls.rmc = RoommanClient(cls.s)

    @classmethod
    def tearDownClass(cls):
        cls.p.terminate()
        cls.p.wait()
        cls.s.close()
        try:
            os.replace("roommanfile.dat.bak", "roommanfile.dat")
        except FileNotFoundError:
            pass

    def test_01_init(self):
        """
        Test database initialization
        """
        msgid, rpcid = self.rmc.init_lib()
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        self.assertIsNone(error_code)

    def test_02_create_room_success(self):
        """
        Test successful room creation
        """
        msgid, rpcid = self.rmc.init_lib()
        success, _, _, _ = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        msgid, rpcid = self.rmc.create_room(self.BUILDING_0, self.ROOM_0, self.CAPACITY_0)
        success, rid, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        self.assertEqual(rid, self.HASH_0)
        self.assertIsNone(error_code)

    def test_03_create_room_no_init(self):
        """
        Test successful room creation
        """
        prepare_database("")
        msgid, rpcid = self.rmc.create_room(self.BUILDING_0, self.ROOM_0, self.CAPACITY_0)
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(success)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_STORE)

    def test_03_delete_room(self):
        """
        Test successful room deletion
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.delete_room(self.HASH_0)
        success, retval, out, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        self.assertEqual(retval, 0)
        self.assertIsNone(out)
        self.assertIsNone(error_code)

    def test_03_create_duplicate(self):
        """
        Test error on trying to create a room twice
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.create_room(self.BUILDING_0, self.ROOM_0, self.CAPACITY_0)
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(success)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_DUPLICATE)

    def test_04_lookup(self):
        """
        Test successful lookup
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.lookup(self.BUILDING_0, self.ROOM_0)
        success, rid, _, _ = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        self.assertEqual(rid, self.HASH_0)

    def test_05_readentry(self):
        """
        Test read entry
        """
        prepare_database("testdata01")
        roominfo = self.rmc.read_entry(self.HASH_0)
        self.assertIsNotNone(roominfo)
        self.assertIn("building", roominfo.keys())
        self.assertIn("room", roominfo.keys())
        self.assertIn("reserved_for", roominfo.keys())
        self.assertIn("capacity", roominfo.keys())
        self.assertIn("reserved", roominfo.keys())
        self.assertEqual(roominfo["building"], self.BUILDING_0)
        self.assertEqual(roominfo["room"], self.ROOM_0)
        self.assertEqual(roominfo["reserved_for"], self.DURATION_0)
        self.assertEqual(roominfo["capacity"], self.CAPACITY_0)
        self.assertEqual(roominfo["reserved"], "free")

    def test_06_directory_all(self):
        """
        Test reading all rooms from any building
        """
        prepare_database("testdata01")
        roomlist = self.rmc.list_rooms()
        self.assertGreater(len(roomlist), 0)
        prepare_database("testdata02")
        roomlist = self.rmc.list_rooms()
        self.assertGreater(len(roomlist), 2)

    def test_07_directory_one(self):
        """
        Test reading all rooms from one building
        """
        prepare_database("testdata02")
        roomlist = self.rmc.list_rooms(self.BUILDING_0)
        self.assertGreater(len(roomlist), 0)

    def test_08_update_capacity(self):
        """
        Test updating the room capacity
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.update_room(self.HASH_0, self.CAPACITY_1, self.DURATION_1)
        success, _, out, _ = self.rmc.handle_response(msgid, rpcid)
        self.assertTrue(success)
        self.assertIsNone(out)
        roominfo = self.rmc.read_entry(self.HASH_0)
        self.assertEqual(roominfo["capacity"], self.CAPACITY_1)

    def test_09_update_reservation(self):
        """
        Test toggling room reservation
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.update_room(self.HASH_0, self.CAPACITY_1, self.DURATION_2)
        _, _, _, _= self.rmc.handle_response(msgid, rpcid)
        roominfo = self.rmc.read_entry(self.HASH_0)
        self.assertIsNotNone(roominfo)
        self.assertEqual(roominfo["reserved"], "reserved")

    def test_10_lookup_failure(self):
        """
        Test lookup of an invalid building and room
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.lookup(self.BUILDING_INVALID, self.ROOM_INVALID)
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(success)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_INVALID_ROOM)

    def test_11_lookup_failure(self):
        """
        Test lookup of an invalid building and valid room
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.lookup(self.BUILDING_INVALID, self.ROOM_0)
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(success)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_INVALID_ROOM)

    def test_12_lookup_failure(self):
        """
        Test lookup of an valid building and invalid room
        """
        prepare_database("testdata01")
        msgid, rpcid = self.rmc.lookup(self.BUILDING_0, self.ROOM_INVALID)
        success, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(success)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_INVALID_ROOM)

    def test_13_readentry_failure(self):
        """
        Test readentry on invalid room
        """
        prepare_database("testdata01")
        roominfo = self.rmc.read_entry(self.HASH_INVALID)
        self.assertIsNone(roominfo)

    def test_14_directory_all_empty(self):
        """
        Test directory call on empty database
        """
        try:
            os.unlink("roommanfile.dat")
        except FileNotFoundError:
            pass
        roomlist = self.rmc.list_rooms()
        self.assertEqual(len(roomlist), 0)

    def test_15_toggle_failure(self):
        """
        Test room reservation on invalid room
        """
        prepare_database("testdata02")
        msgid, rpcid = self.rmc.update_room(self.HASH_INVALID, self.CAPACITY_1, self.DURATION_2)
        result, _, _, error_code = self.rmc.handle_response(msgid, rpcid)
        self.assertFalse(result)
        self.assertEqual(error_code, self.rmc.ROOMMAN_ERR_INVALID_ROOM)

        roominfo = self.rmc.read_entry(self.HASH_0)
        self.assertIsNotNone(roominfo)
        self.assertEqual(roominfo["reserved"], "free")

        roominfo = self.rmc.read_entry(self.HASH_1)
        self.assertIsNotNone(roominfo)
        self.assertEqual(roominfo["reserved"], "free")

if __name__ == '__main__':
    unittest.main()
