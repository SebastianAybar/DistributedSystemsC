"""
Roommanager REST-API
"""
import argparse
from typing import Optional, List

from pathlib import Path

import uvicorn
from fastapi import FastAPI, Query, Request, Response, HTTPException
from starlette.responses import FileResponse
from pydantic import BaseModel

from roomman import roomman

DB_FILE = Path("./roommanfile.dat")
VERSION = "2025-06-20-01"

app = FastAPI()

@app.get("/")
def read_root():
    """
    Root resource
    """
    server_dir = Path(__file__).parent
    return FileResponse(server_dir / 'index.html')

class VersionResult(BaseModel):
    """
    Version of the REST API.
    """
    version: str

@app.get("/version")
def get_version() -> VersionResult:
    """
    Get the REST API Version string.
    """
    return { "version": VERSION }

class RoommanResult(BaseModel):
    """
    Result of regular roommanager function.
    """
    result: str

class RoommanBuildingListResource(BaseModel):
    """
    A list of roommanager building resources.
    """
    buildings: List[str]

class RoommanRoomListResource(BaseModel):
    """
    A list of roommanager room resources.
    """
    rooms: List[str]

@app.get("/roomman/")
def check_db() -> RoommanResult:
    """
    Check if database has been initialized
    """
    result = "Database does not yet exist"
    if DB_FILE.is_file():
        result = "Database already exists"
    return { "result": result }

def check_error(result: int):
    """
    Check if a room manager function was successful and raise the corresponding error if not.
    """
    if result == roomman.ROOMMAN_ERR_INVALID_ROOM:
        raise HTTPException(status_code=404, detail="Room not found")
    if result == roomman.ROOMMAN_ERR_DUPLICATE:
        raise HTTPException(status_code=409, detail="Room already exists in database")
    if result == roomman.ROOMMAN_ERR_NAMETOOLONG:
        raise HTTPException(status_code=413, detail="Name too long.")
    if result == roomman.ROOMMAN_ERR_STORE:
        raise HTTPException(status_code=500, detail="Error while storing the "
                            "room information in the database")
    if result == roomman.ROOMMAN_ERR_CORRUPT:
        raise HTTPException(status_code=500, detail="Could not access database")

class InitParams(BaseModel):
    """
    Parameters for init
    """
    reset: bool
    default_capacity: int | None = None

@app.post("/roomman/")
async def roomman_init(
    reset: Optional[bool] = Query(None),
    default_capacity: Optional[int] = Query(None),
    body: Optional[InitParams] = None
    ) -> RoommanResult:
    """
    Initialized roommanager database
    """
    reset_value = reset if reset is not None else body.reset if body is not None else False
    if default_capacity is None and body is not None and body.default_capacity is not None:
        default_capacity = body.default_capacity
    if default_capacity is None:
        default_capacity = 20
    result = roomman.init(reset_value, default_capacity)
    if result < 0:
        raise HTTPException(status_code=500, detail="Could not initialize room manager")
    return { "result": "Room manager initialized" }

@app.get("/roomman/buildings/")
async def roomman_buildings() -> RoommanBuildingListResource:
    """
    Get all building names from data base
    """
    buildings = set()
    room_id, res = roomman.directory()
    if res < roomman.ROOMMAN_ERR_FATAL:
        check_error(res)
    while res >= 0:
        entry = roomman.readentry(room_id)
        check_error(entry)
        room_id, res = roomman.directory(res)
        if res < roomman.ROOMMAN_ERR_FATAL:
            check_error(res)
        buildings.add(entry[1])
    return { "buildings": buildings }

@app.get("/roomman/buildings/{building_name}")
def rooms_in_building(building_name: str) -> RoommanRoomListResource:
    """
    Get all room names for a certain building
    """
    rooms = set()
    room_id, res = roomman.directory(building=building_name)
    if res < roomman.ROOMMAN_ERR_FATAL:
        check_error(res)
    while res >= 0:
        entry = roomman.readentry(room_id)
        check_error(entry)
        room_id, res = roomman.directory(res, building_name)
        if res < roomman.ROOMMAN_ERR_FATAL:
            check_error(res)
        rooms.add(entry[2])
    return { "rooms": rooms }

class CreateParams(BaseModel):
    """
    Parameters for init
    """
    name: str
    capacity: int | None = None

class RoommanRoomDetails(BaseModel):
    """
    Details of a room in the database.
    """
    capacity: int
    reservation_duration: int

@app.get("/roomman/buildings/{building_name}/rooms/{room_name}")
def get_room_details(
        building_name: str,
        room_name: str
        ) -> RoommanRoomDetails:
    """
    Read a room entry from the database
    """
    room_id = roomman.lookup(building_name, room_name)
    check_error(room_id)
    result = roomman.readentry(room_id)
    return { "capacity": result[3], "reservation_duration": result[4] }

@app.post("/roomman/buildings/{building_name}/rooms/")
def create_room(
        request: Request,
        response: Response,
        building_name: str,
        name: Optional[str] = Query(None),
        capacity: Optional[int] = Query(None),
        body: Optional[CreateParams] = None
        ) -> RoommanResult:
    """
    Create a new room in roommanager database
    """
    if name is None and (body is None or body.name is None):
        raise HTTPException(400, "Room name must be specified")
    room_name = name or body.name
    if capacity is None:
        if body is not None and body.capacity is not None:
            capacity = body.capacity
    if capacity is None:
        capacity = 0
    result = roomman.create_room(building_name, room_name, capacity)
    check_error(result)
    response.headers["Location"] = f"{str(request.base_url)[:-1]}{request.url.path}"
    return { "result": "Room created" }

@app.delete("/roomman/buildings/{building_name}/rooms/{room_name}")
def delete_room(
        building_name: str,
        room_name: str
        ) -> RoommanResult:
    """
    Delete a room from the database
    """
    room_id = roomman.lookup(building_name, room_name)
    check_error(room_id)
    result = roomman.delete_room(room_id)
    check_error(result)
    return { "result": "Room deleted" }

class UpdateParams(BaseModel):
    """
    Parameters for init
    """
    capacity: int | None = None
    reservation_duration: int | None = None

@app.put("/roomman/buildings/{building_name}/rooms/{room_name}")
def update_room(
        building_name: str,
        room_name: str,
        capacity: Optional[int] = Query(None),
        reservation_duration: Optional[int] = Query(None),
        body: Optional[UpdateParams] = None
        ) -> RoommanResult:
    """
    Update a room from the database
    """

    room_id = roomman.lookup(building_name, room_name)
    check_error(room_id)

    entry = roomman.readentry(room_id)

    if capacity is None:
        if body is not None and body.capacity is not None:
            capacity = body.capacity
    if capacity is None:
        capacity = entry[3]
    if reservation_duration is None:
        if body is not None and body.reservation_duration is not None:
            reservation_duration = body.reservation_duration
    if reservation_duration is None:
        reservation_duration = entry[4]

    result = roomman.update(room_id, capacity, reservation_duration)
    check_error(result)
    return { "result": "Room information updated" }


if __name__ == "__main__":
    # Create the parser
    parser = argparse.ArgumentParser(description="Start the roommanager REST-API server.")

    # Add arguments
    parser.add_argument('--secure', action='store_true', help='Enable TLS encryption')

    # Parse arguments
    args = parser.parse_args()

    if args.secure:
        uvicorn.run("main:app", host="0.0.0.0", port=8443,
                    ssl_keyfile='./key.pem', ssl_certfile='./cert.pem')
    else:
        uvicorn.run("main:app", host="0.0.0.0", port=8080)
